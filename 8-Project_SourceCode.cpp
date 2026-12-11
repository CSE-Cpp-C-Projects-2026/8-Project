#include<iostream>
#include<fstream>
#include<sstream>
#include<vector>
#include<map>
#include<algorithm>
#include<string>
using namespace std;
vector<string> split(string s){
vector<string> v;
string t;
stringstream ss(s);
while(getline(ss,t,'|'))v.push_back(t);
return v;
}
template<class T>
T bigger(T a,T b){
if(a>b)return a;
return b;
}
class Record{
protected:
string id;
public:
Record(){id="";}
virtual ~Record(){}
string getId(){return id;}
void setId(string i){id=i;}
virtual void input()=0;
virtual void show()=0;
virtual string toLine()=0;
virtual void fromLine(string line)=0;
};
template<class T>
class Store{
vector<T*> list;
string file;
public:
Store(string f){file=f;}
~Store(){
for(int i=0;i<list.size();i++)delete list[i];
}
vector<T*>& getAll(){return list;}
T* find(string id){
for(int i=0;i<list.size();i++)
if(list[i]->getId()==id)return list[i];
return NULL;
}
void add(){
string i;
cout<<"Enter ID: ";
cin>>i;
if(find(i)!=NULL)throw "Duplicate ID";
T* p=new T();
p->setId(i);
try{
p->input();
}catch(const char* e){
delete p;
throw;
}
list.push_back(p);
cout<<"Record saved\n";
}
void search(){
string i;
cout<<"Enter ID: ";
cin>>i;
T* p=find(i);
if(p==NULL)cout<<"Record not found\n";
else p->show();
}
void update(){
string i;
cout<<"Enter ID to update: ";
cin>>i;
T* p=find(i);
if(p==NULL)throw "Record not found";
p->input();
cout<<"Record updated\n";
}
void remove(){
string i;
cout<<"Enter ID to delete: ";
cin>>i;
for(int k=0;k<list.size();k++){
if(list[k]->getId()==i){
delete list[k];
list.erase(list.begin()+k);
cout<<"Record deleted\n";
return;
}
}
throw "Record not found";
}
void showAll(){
if(list.empty())cout<<"No records\n";
for(int i=0;i<list.size();i++)list[i]->show();
}
void collect(vector<Record*>& v){
for(int i=0;i<list.size();i++)v.push_back(list[i]);
}
void save(){
ofstream f(file.c_str());
if(!f){
cout<<"Cannot write "<<file<<endl;
return;
}
for(int i=0;i<list.size();i++)f<<list[i]->toLine()<<endl;
}
void load(){
ifstream f(file.c_str());
if(!f){
cout<<file<<" not found, starting empty\n";
return;
}
string line;
while(getline(f,line)){
T* p=new T();
try{
p->fromLine(line);
list.push_back(p);
}catch(...){
delete p;
cout<<"Bad line skipped in "<<file<<endl;
}
}
}
};
void checkInput(){
if(cin.fail()){
cin.clear();
cin.ignore(1000,'\n');
throw "Invalid input";
}
}
class Plot:public Record{
string name,soil;
double area,used;
public:
Plot(){area=0;used=0;}
Plot(string i,string n,double a,string s){
id=i;name=n;area=a;soil=s;used=0;
}
double getArea(){return area;}
double freeArea(){return area-used;}
void reserve(double a){used+=a;}
void release(double a){used-=a;}
void input(){
string n,s;
double a;
cout<<"Enter name, area(acres) and soil: ";
cin>>n>>a>>s;
checkInput();
if(a<=0||a>1000)throw "Area must be between 1 and 1000";
if(a<used)throw "Area is less than the area already planned";
name=n;area=a;soil=s;
}
void show(){
cout<<id<<" "<<name<<" area:"<<area<<" free:"<<freeArea()<<" soil:"<<soil<<endl;
}
string toLine(){
return id+"|"+name+"|"+to_string(area)+"|"+soil+"|"+to_string(used);
}
void fromLine(string line){
vector<string> v=split(line);
if(v.size()!=5)throw "Bad line";
*this=Plot(v[0],v[1],stod(v[2]),v[3]);
used=stod(v[4]);
}
};
class Crop:public Record{
string name,season;
double seedRate;
public:
Crop(){seedRate=0;}
string getSeason(){return season;}
double getSeedRate(){return seedRate;}
void input(){
string n,s;
double r;
cout<<"Enter name, season(Kharif/Rabi/Summer) and seed rate per acre: ";
cin>>n>>s>>r;
checkInput();
if(s!="Kharif"&&s!="Rabi"&&s!="Summer")throw "Season must be Kharif, Rabi or Summer";
if(r<=0)throw "Seed rate must be more than zero";
name=n;season=s;seedRate=r;
}
void show(){
cout<<id<<" "<<name<<" "<<season<<" seed/acre:"<<seedRate<<endl;
}
string toLine(){
return id+"|"+name+"|"+season+"|"+to_string(seedRate);
}
void fromLine(string line){
vector<string> v=split(line);
if(v.size()!=4)throw "Bad line";
id=v[0];name=v[1];season=v[2];seedRate=stod(v[3]);
}
};
class Resource:public Record{
string name;
double qty,cost;
public:
Resource(){qty=0;cost=0;}
double getQty(){return qty;}
double getCost(){return cost;}
void use(double q){
if(q>qty)throw "Not enough stock";
qty-=q;
}
void addBack(double q){qty+=q;}
void input(){
string n;
double q,c;
cout<<"Enter name, quantity and cost per unit: ";
cin>>n>>q>>c;
checkInput();
if(q<=0||c<=0)throw "Quantity and cost must be more than zero";
name=n;qty=q;cost=c;
}
void show(){
cout<<id<<" "<<name<<" stock:"<<qty<<" cost:"<<cost;
if(qty<10)cout<<" (LOW)";
cout<<endl;
}
string toLine(){
return id+"|"+name+"|"+to_string(qty)+"|"+to_string(cost);
}
void fromLine(string line){
vector<string> v=split(line);
if(v.size()!=4)throw "Bad line";
id=v[0];name=v[1];qty=stod(v[2]);cost=stod(v[3]);
}
};
Store<Plot> plots("plots.txt");
Store<Crop> crops("crops.txt");
Store<Resource> resources("resources.txt");
class Plan:public Record{
string plotId,cropId,resId,season,status;
double area,need,cost;
public:
Plan(){area=0;need=0;cost=0;status="Planned";}
string getSeason(){return season;}
double getCost(){return cost;}
double getArea(){return area;}
void input(){
string p,c,r,s;
double a;
cout<<"Enter plot ID, crop ID, seed resource ID, season and area: ";
cin>>p>>c>>r>>s>>a;
checkInput();
Plot* pl=plots.find(p);
Crop* cr=crops.find(c);
Resource* re=resources.find(r);
if(pl==NULL||cr==NULL||re==NULL)throw "Unknown plot, crop or resource ID";
if(s!=cr->getSeason())throw "This crop does not belong to that season";
if(a<=0)throw "Area must be more than zero";
if(a>pl->freeArea())throw "Not enough free area in the plot";
double n=a*cr->getSeedRate();
re->use(n);
pl->reserve(a);
plotId=p;cropId=c;resId=r;season=s;area=a;need=n;
cost=n*re->getCost();
status="Planned";
}
void changeStatus(string s){
if(status=="Planned"&&s=="Growing")status=s;
else if(status=="Growing"&&s=="Harvested")status=s;
else if(status=="Planned"&&s=="Cancelled"){
Plot* pl=plots.find(plotId);
Resource* re=resources.find(resId);
if(pl!=NULL)pl->release(area);
if(re!=NULL)re->addBack(need);
status=s;
}
else throw "Invalid status change";
}
string getStatus(){return status;}
void show(){
cout<<id<<" plot:"<<plotId<<" crop:"<<cropId<<" "<<season<<" area:"<<area<<" cost:"<<cost<<" "<<status<<endl;
}
string toLine(){
return id+"|"+plotId+"|"+cropId+"|"+resId+"|"+season+"|"+status+"|"+to_string(area)+"|"+to_string(need)+"|"+to_string(cost);
}
void fromLine(string line){
vector<string> v=split(line);
if(v.size()!=9)throw "Bad line";
id=v[0];plotId=v[1];cropId=v[2];resId=v[3];season=v[4];status=v[5];
area=stod(v[6]);need=stod(v[7]);cost=stod(v[8]);
}
friend void bill(Plan& p);
};
void bill(Plan& p){
cout<<"----- BILL -----\n";
cout<<"Plan: "<<p.id<<endl;
cout<<"Plot: "<<p.plotId<<"  Crop: "<<p.cropId<<endl;
cout<<"Area: "<<p.area<<" acres"<<endl;
cout<<"Seed used: "<<p.need<<endl;
cout<<"Total cost: "<<p.cost<<endl;
}
Store<Plan> plans("plans.txt");
class Yield:public Record{
string planId;
double kg,price;
public:
Yield(){kg=0;price=0;}
string getPlanId(){return planId;}
double getKg(){return kg;}
void input(){
string p;
double k,pr;
cout<<"Enter plan ID, kg harvested and price per kg: ";
cin>>p>>k>>pr;
checkInput();
Plan* pl=plans.find(p);
if(pl==NULL)throw "Unknown plan ID";
if(pl->getStatus()!="Harvested")throw "Plan is not harvested yet";
if(k<=0||pr<=0)throw "Kg and price must be more than zero";
planId=p;kg=k;price=pr;
}
void show(){
cout<<id<<" plan:"<<planId<<" kg:"<<kg<<" price:"<<price<<" income:"<<kg*price<<endl;
}
string toLine(){
return id+"|"+planId+"|"+to_string(kg)+"|"+to_string(price);
}
void fromLine(string line){
vector<string> v=split(line);
if(v.size()!=4)throw "Bad line";
id=v[0];planId=v[1];kg=stod(v[2]);price=stod(v[3]);
}
};
Store<Yield> yields("yields.txt");
template<class T>
void crud(Store<T>& s,string name){
int c;
do{
cout<<"\n"<<name<<"\n1.Add 2.Search 3.Update 4.Delete 5.Display 0.Back\nChoice: ";
cin>>c;
if(cin.fail()){
cin.clear();
cin.ignore(1000,'\n');
c=-1;
}
try{
if(c==1)s.add();
else if(c==2)s.search();
else if(c==3)s.update();
else if(c==4)s.remove();
else if(c==5)s.showAll();
else if(c!=0)cout<<"Invalid option\n";
}catch(const char* e){
cout<<"Error: "<<e<<endl;
}
}while(c!=0);
}
void planMenu(){
int c;
string id;
do{
cout<<"\nPLANS\n1.Add 2.Search 3.Display 4.Change status 5.Bill 0.Back\nChoice: ";
cin>>c;
if(cin.fail()){
cin.clear();
cin.ignore(1000,'\n');
c=-1;
}
try{
if(c==1)plans.add();
else if(c==2)plans.search();
else if(c==3)plans.showAll();
else if(c==4||c==5){
cout<<"Enter plan ID: ";
cin>>id;
Plan* p=plans.find(id);
if(p==NULL)throw "Plan not found";
if(c==5)bill(*p);
else{
string s;
cout<<"New status(Growing/Harvested/Cancelled): ";
cin>>s;
p->changeStatus(s);
cout<<"Status updated\n";
}
}
else if(c!=0)cout<<"Invalid option\n";
}catch(const char* e){
cout<<"Error: "<<e<<endl;
}
}while(c!=0);
}
bool byArea(Plot* a,Plot* b){
return a->getArea()<b->getArea();
}
void reportMenu(){
int c;
do{
cout<<"\nREPORTS\n1.Season wise cost 2.Plots sorted by area 3.Yield per acre 4.Low stock 0.Back\nChoice: ";
cin>>c;
if(cin.fail()){
cin.clear();
cin.ignore(1000,'\n');
c=-1;
}
if(c==1){
map<string,double> m;
for(int i=0;i<plans.getAll().size();i++){
Plan* p=plans.getAll()[i];
if(p->getStatus()!="Cancelled")m[p->getSeason()]+=p->getCost();
}
if(m.empty())cout<<"No data\n";
map<string,double>::iterator it;
for(it=m.begin();it!=m.end();it++)cout<<it->first<<" total cost: "<<it->second<<endl;
}
else if(c==2){
vector<Plot*> v=plots.getAll();
if(v.empty())cout<<"No data\n";
sort(v.begin(),v.end(),byArea);
double big=0;
for(int i=0;i<v.size();i++){
v[i]->show();
big=bigger(big,v[i]->getArea());
}
if(!v.empty())cout<<"Biggest plot area: "<<big<<endl;
}
else if(c==3){
if(yields.getAll().empty())cout<<"No data\n";
for(int i=0;i<yields.getAll().size();i++){
Yield* y=yields.getAll()[i];
Plan* p=plans.find(y->getPlanId());
if(p!=NULL)cout<<"Plan "<<p->getId()<<": "<<y->getKg()/p->getArea()<<" kg per acre\n";
}
}
else if(c==4){
int found=0;
for(int i=0;i<resources.getAll().size();i++){
Resource* r=resources.getAll()[i];
if(r->getQty()<10){
r->show();
found++;
}
}
if(found==0)cout<<"No low stock items\n";
}
else if(c!=0)cout<<"Invalid option\n";
}while(c!=0);
}
int main(){
plots.load();
crops.load();
resources.load();
plans.load();
yields.load();
int c;
do{
cout<<"\n===== SMART FARM SYSTEM =====\n1.Plots 2.Crops 3.Inventory 4.Plans 5.Yield 6.Reports 7.Show all records 0.Save and Exit\nChoice: ";
cin>>c;
if(cin.fail()){
cin.clear();
cin.ignore(1000,'\n');
c=-1;
}
if(c==1)crud(plots,"PLOTS");
else if(c==2)crud(crops,"CROPS");
else if(c==3)crud(resources,"INVENTORY");
else if(c==4)planMenu();
else if(c==5)crud(yields,"YIELD");
else if(c==6)reportMenu();
else if(c==7){
vector<Record*> all;
plots.collect(all);
crops.collect(all);
resources.collect(all);
plans.collect(all);
yields.collect(all);
if(all.empty())cout<<"No records\n";
for(int i=0;i<all.size();i++)all[i]->show();
}
else if(c!=0)cout<<"Invalid option\n";
}while(c!=0);
plots.save();
crops.save();
resources.save();
plans.save();
yields.save();
cout<<"Data saved. Bye!\n";
return 0;
}
