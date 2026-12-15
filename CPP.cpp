#include<bits/stdc++.h>
using namespace std;
int id,age;
string contact;
string name,bloodgroup,location;
int a=0,b=0,ab=0,o=0,an=0,bn=0,abn=0,on=0;
string requester,reqGroup,reqUrgency;
int reqUnits,reqId;
string toUpperStr(string s){
    for(int i=0;i<(int)s.size();i++){
        s[i]=toupper(s[i]);
    }
    return s;
}
string toLowerStr(string s){
    for(int i=0;i<(int)s.size();i++){
        s[i]=tolower(s[i]);
    }
    return s;
}
bool validGroup(string g){
    string groups[]={"A+","A-","B+","B-","AB+","AB-","O+","O-"};
    for(string x:groups){
        if(g==x){
            return true;
        }
    }
    return false;
}
bool validContact(string c){
    if(c.size()!=10){
        return false;
    }
    for(int i=0;i<10;i++){
        if(!isdigit(c[i])){
            return false;
        }
    }
    return true;
}
class Date{
public:
    int day;
    int month;
    int year;
    Date(){
        day=1;
        month=1;
        year=2000;
    }
    Date(int day,int mon,int year){
        this->day=day;
        this->month=mon;
        this->year=year;
    }
    bool isLeapYear(){
        if(year%400==0||(year%4==0&&year%100!=0)){
            return true;
        }
        return false;
    }
    bool isValid(){
        if(day<1||year<1900||year>2100||month<1||month>12){
            return false;
        }
        int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
        if(isLeapYear()){
            days[1]=29;
        }
        return day<=days[month-1];
    }
    void displayDate(){
        if(!isValid()){
            cout<<"Invalid date"<<endl;
            return;
        }else{
            if(day<10){
                cout<<"0";
            }
            cout<<day<<"-";
            if(month<10){
                cout<<"0";
            }
            cout<<month<<"-"<<year<<endl;
        }
    }
    static bool isValidStr(string dt){
        if(dt.size()!=10||dt[2]!='-'||dt[5]!='-'){
            return false;
        }
        for(int i=0;i<10;i++){
            if(i!=2&&i!=5&&!isdigit(dt[i])){
                return false;
            }
        }
        int d=stoi(dt.substr(0,2));
        int m=stoi(dt.substr(3,2));
        int y=stoi(dt.substr(6,4));
        Date obj(d,m,y);
        return obj.isValid();
    }
    static int toDays(string dt){
        int d=stoi(dt.substr(0,2));
        int m=stoi(dt.substr(3,2));
        int y=stoi(dt.substr(6,4));
        int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
        if(y%400==0||(y%4==0&&y%100!=0)){
            days[1]=29;
        }
        int total=d;
        for(int i=1900;i<y;i++){
            if(i%400==0||(i%4==0&&i%100!=0)){
                total+=366;
            }else{
                total+=365;
            }
        }
        for(int i=0;i<m-1;i++){
            total+=days[i];
        }
        return total;
    }
};
class Donor{
public:
    int id,age;
    string name,bloodgroup,location,contact,lastDonation;
    bool available;
    Donor(int id,int age,string name,string bloodgroup,string contact,string location,bool available=true,string lastDonation="Never"){
        this->id=id;
        this->age=age;
        this->name=name;
        this->bloodgroup=bloodgroup;
        this->contact=contact;
        this->location=location;
        this->available=available;
        this->lastDonation=lastDonation;
    }
    void print(){
        cout<<"Donor Id : "<<id<<endl;
        cout<<"Donor Age : "<<age<<endl;
        cout<<"Name : "<<name<<endl;
        cout<<"Bloodgroup : "<<bloodgroup<<endl;
        cout<<"Contact : "<<contact<<endl;
        cout<<"Location : "<<location<<endl;
        cout<<"Available : "<<(available?"Yes":"No")<<endl;
        cout<<"Last Donation : "<<lastDonation<<endl;
    }
    void saveToFile(const string& filename="donors.txt"){
        ofstream file(filename,ios::app);
        if(!file){
            cout<<"Error opening file!"<<endl;
            return;
        }
        file<<id<<"|"<<age<<"|"<<name<<"|"<<bloodgroup<<"|"
            <<contact<<"|"<<location<<"|"<<(available?"1":"0")<<"|"<<lastDonation<<"\n";
        file.close();
        cout<<"Donor saved successfully"<<endl;
    }
    static void saveAll(const vector<Donor>& donors,const string& filename="donors.txt"){
        ofstream file(filename);
        for(const auto& d:donors){
            file<<d.id<<"|"<<d.age<<"|"<<d.name<<"|"<<d.bloodgroup<<"|"
                <<d.contact<<"|"<<d.location<<"|"<<(d.available?"1":"0")<<"|"<<d.lastDonation<<"\n";
        }
        file.close();
    }
    static vector<Donor> loadDonors(const string& filename="donors.txt"){
        vector<Donor> donors;
        ifstream file(filename);
        if(!file){
            return donors;
        }
        string line;
        while(getline(file,line)){
            if(line.empty()){
                continue;
            }
            stringstream ss(line);
            string idStr,ageStr,nm,bg,cnt,loc,avStr,lastStr;
            getline(ss,idStr,'|');
            getline(ss,ageStr,'|');
            getline(ss,nm,'|');
            getline(ss,bg,'|');
            getline(ss,cnt,'|');
            getline(ss,loc,'|');
            if(!getline(ss,avStr,'|')){
                avStr="1";
            }
            if(!getline(ss,lastStr,'|')||lastStr.empty()){
                lastStr="Never";
            }
            try{
                donors.push_back(Donor(stoi(idStr),stoi(ageStr),nm,bg,cnt,loc,avStr=="1",lastStr));
            }catch(...){}
        }
        return donors;
    }
};
bool validAge(int age){
    if(age>=18&&age<=65){
        cout<<"You are eligible to donate"<<endl;
        return true;
    }else{
        cout<<"You are not eligible (age must be 18-65)"<<endl;
        return false;
    }
}
bool getdetails(){
    cout<<"Enter Donor Id : "<<endl;
    cin>>id;
    vector<Donor> existing=Donor::loadDonors();
    for(const auto& d:existing){
        if(d.id==id){
            cout<<"Duplicate Donor Id!"<<endl;
            return false;
        }
    }
    cout<<"Enter Donor age : "<<endl;
    cin>>age;
    if(!validAge(age)){
        return false;
    }
    cout<<"Enter Contact (10 digits) : "<<endl;
    cin>>contact;
    if(!validContact(contact)){
        cout<<"Invalid contact! Must be 10 digits."<<endl;
        return false;
    }
    cin.ignore();
    cout<<"Enter name : "<<endl;
    getline(cin,name);
    cout<<"Enter Blood Group : "<<endl;
    getline(cin,bloodgroup);
    bloodgroup=toUpperStr(bloodgroup);
    if(!validGroup(bloodgroup)){
        cout<<"Invalid blood group!"<<endl;
        return false;
    }
    cout<<"Enter Location : "<<endl;
    getline(cin,location);
    return true;
}
class SearchDonor{
public:
    void searchById(int searchId){
        vector<Donor> donors=Donor::loadDonors("donors.txt");
        bool found=false;
        for(auto& d:donors){
            if(d.id==searchId){
                found=true;
                cout<<"\nDonor Found!"<<endl;
                d.print();
                break;
            }
        }
        if(!found){
            cout<<"Donor not found!"<<endl;
        }
    }
};
bool validRequester(string n){
    if(n.length()<2){
        return false;
    }
    for(char c:n){
        if(!isalpha(c)&&c!=' '){
            return false;
        }
    }
    return true;
}
bool validUnits(int u){
    if(u<=0){
        cout<<"Reject Request"<<endl;
        return false;
    }else{
        return true;
    }
}
void getRequestDetails(){
    cout<<"Enter Requester id : ";
    cin>>reqId;
    cin.ignore();
    do{
        cout<<"Enter Requester name : "<<endl;
        getline(cin,requester);
        if(!validRequester(requester)){
            cout<<"Invalid name. Use letters and spaces only"<<endl;
        }
    }while(!validRequester(requester));
    do{
        cout<<"Enter Blood Group (A+,A-,B+,B-,AB+,AB-,O+,O-) : "<<endl;
        getline(cin,reqGroup);
        reqGroup=toUpperStr(reqGroup);
        if(!validGroup(reqGroup)){
            cout<<"Invalid blood group"<<endl;
        }
    }while(!validGroup(reqGroup));
    cout<<"Enter Units required (1-10) : "<<endl;
    cin>>reqUnits;
    cin.ignore();
    cout<<"Enter Urgency (Normal/Urgent/Emergency) : "<<endl;
    getline(cin,reqUrgency);
    if(reqUrgency.empty()){
        reqUrgency="Normal";
    }
}
class BloodRequest{
public:
    int reqId,units;
    string requester,bloodgroup,status,urgency;
    BloodRequest(int reqId,string requester,string bloodgroup,int units,string status="Submitted",string urgency="Normal"){
        this->reqId=reqId;
        this->requester=requester;
        this->bloodgroup=bloodgroup;
        this->units=units;
        this->status=status;
        this->urgency=urgency;
    }
    void print(){
        cout<<"Request Id : "<<reqId<<endl;
        cout<<"Requester : "<<requester<<endl;
        cout<<"Bloodgroup : "<<bloodgroup<<endl;
        cout<<"Units : "<<units<<endl;
        cout<<"Status : "<<status<<endl;
        cout<<"Urgency : "<<urgency<<endl;
    }
    bool isClosed(){
        return status=="Cancelled"||status=="Fulfilled";
    }
    bool isPending(){
        return status=="Submitted"||status=="Matching";
    }
    void saveToFile(const string& filename="requests.txt"){
        ofstream file(filename,ios::app);
        if(!file){
            cout<<"Error opening file!"<<endl;
            return;
        }
        file<<reqId<<"|"<<requester<<"|"<<bloodgroup<<"|"<<units<<"|"<<status<<"|"<<urgency<<"\n";
        file.close();
        cout<<"Requester registered successfully"<<endl;
    }
    static void saveAll(const vector<BloodRequest>& requests,const string& filename="requests.txt"){
        ofstream file(filename);
        for(const auto& r:requests){
            file<<r.reqId<<"|"<<r.requester<<"|"<<r.bloodgroup<<"|"<<r.units<<"|"<<r.status<<"|"<<r.urgency<<"\n";
        }
        file.close();
    }
    static vector<BloodRequest> loadRequests(const string& filename="requests.txt"){
        vector<BloodRequest> requests;
        ifstream file(filename);
        if(!file){
            return requests;
        }
        string line;
        while(getline(file,line)){
            if(line.empty()){
                continue;
            }
            stringstream ss(line);
            string idStr,nm,bg,uStr,stStr,urgStr;
            getline(ss,idStr,'|');
            getline(ss,nm,'|');
            getline(ss,bg,'|');
            getline(ss,uStr,'|');
            if(!getline(ss,stStr,'|')||stStr.empty()){
                stStr="Submitted";
            }
            if(!getline(ss,urgStr,'|')||urgStr.empty()){
                urgStr="Normal";
            }
            try{
                requests.push_back(BloodRequest(stoi(idStr),nm,bg,stoi(uStr),stStr,urgStr));
            }catch(...){}
        }
        return requests;
    }
};
bool searchRequesterById(string filename,int searchId){
    vector<BloodRequest> requests=BloodRequest::loadRequests(filename);
    if(requests.empty()){
        cout<<"No requests found in "<<filename<<endl;
        return true;
    }
    for(auto& r:requests){
        if(r.reqId==searchId){
            r.print();
            return true;
        }
    }
    cout<<"You entered wrong requester id. Please enter correctly."<<endl;
    return false;
}
class BloodInventory{
public:
    static void loadInventory(){
        ifstream file("inventory.txt");
        if(!file){
            return;
        }
        string grp;
        int val;
        a=b=ab=o=an=bn=abn=on=0;
        while(file>>grp>>val){
            if(grp=="A+"){a=val;}
            else if(grp=="B+"){b=val;}
            else if(grp=="A-"){an=val;}
            else if(grp=="B-"){bn=val;}
            else if(grp=="AB+"){ab=val;}
            else if(grp=="AB-"){abn=val;}
            else if(grp=="O+"){o=val;}
            else if(grp=="O-"){on=val;}
        }
        file.close();
    }
    static void saveInventory(){
        ofstream file("inventory.txt");
        file<<"A+ "<<a<<"\n";
        file<<"B+ "<<b<<"\n";
        file<<"A- "<<an<<"\n";
        file<<"B- "<<bn<<"\n";
        file<<"AB+ "<<ab<<"\n";
        file<<"AB- "<<abn<<"\n";
        file<<"O+ "<<o<<"\n";
        file<<"O- "<<on<<"\n";
        file.close();
    }
    static int getStock(string grp){
        loadInventory();
        if(grp=="A+"){return a;}
        if(grp=="B+"){return b;}
        if(grp=="A-"){return an;}
        if(grp=="B-"){return bn;}
        if(grp=="AB+"){return ab;}
        if(grp=="AB-"){return abn;}
        if(grp=="O+"){return o;}
        if(grp=="O-"){return on;}
        return 0;
    }
    static void addStock(string grp,int units){
        loadInventory();
        if(units<=0){
            return;
        }
        if(grp=="A+"){a+=units;}
        else if(grp=="B+"){b+=units;}
        else if(grp=="A-"){an+=units;}
        else if(grp=="B-"){bn+=units;}
        else if(grp=="AB+"){ab+=units;}
        else if(grp=="AB-"){abn+=units;}
        else if(grp=="O+"){o+=units;}
        else if(grp=="O-"){on+=units;}
        saveInventory();
    }
    static bool useStock(string grp,int units){
        loadInventory();
        if(units<=0||getStock(grp)<units){
            return false;
        }
        if(grp=="A+"){a-=units;}
        else if(grp=="B+"){b-=units;}
        else if(grp=="A-"){an-=units;}
        else if(grp=="B-"){bn-=units;}
        else if(grp=="AB+"){ab-=units;}
        else if(grp=="AB-"){abn-=units;}
        else if(grp=="O+"){o-=units;}
        else if(grp=="O-"){on-=units;}
        saveInventory();
        return true;
    }
    void displayInventory(){
        loadInventory();
        cout<<"Simulated Inventory (SIMULATED - not real stock):"<<endl;
        cout<<"A+ Group : "<<a<<endl;
        cout<<"B+ Group : "<<b<<endl;
        cout<<"A- Group : "<<an<<endl;
        cout<<"B- Group : "<<bn<<endl;
        cout<<"AB+ Group : "<<ab<<endl;
        cout<<"AB- Group : "<<abn<<endl;
        cout<<"O+ Group : "<<o<<endl;
        cout<<"O- Group : "<<on<<endl;
    }
};
class CompatibilityService{
public:
    static vector<string> getReciptant(string rec){
        rec=toUpperStr(rec);
        if(rec=="A+"){
            return {"O-","O+","A+","A-"};
        }else if(rec=="A-"){
            return {"O-","A-"};
        }else if(rec=="O+"){
            return {"O+","O-"};
        }else if(rec=="O-"){
            return {"O-"};
        }else if(rec=="AB+"){
            return {"O-","O+","A+","A-","B+","B-","AB+","AB-"};
        }else if(rec=="AB-"){
            return {"O-","A-","B-","AB-"};
        }else if(rec=="B+"){
            return {"O+","O-","B+","B-"};
        }else if(rec=="B-"){
            return {"O-","B-"};
        }
        return {};
    }
    static void displayDetails(string reciptant){
        vector<string> list=getReciptant(reciptant);
        if(list.empty()){
            cout<<"Invalid blood group!"<<endl;
            return;
        }
        cout<<"Compatible Donor Bloodgroup for "<<toUpperStr(reciptant)<<" : ";
        for(string g:list){
            cout<<g<<" ";
        }
        cout<<endl;
    }
};
class MatchingService{
public:
    static vector<Donor> findCompatibleDonors(string recGroup,string todayDate,bool printOut=true){
        vector<Donor> all=Donor::loadDonors();
        vector<string> ok=CompatibilityService::getReciptant(recGroup);
        vector<Donor> matches;
        if(!Date::isValidStr(todayDate)){
            if(printOut){
                cout<<"Invalid date format! Use dd-mm-yyyy."<<endl;
            }
            return matches;
        }
        for(auto& d:all){
            if(find(ok.begin(),ok.end(),d.bloodgroup)==ok.end()){
                continue;
            }
            if(!d.available){
                continue;
            }
            if(d.lastDonation!="Never"&&Date::isValidStr(d.lastDonation)){
                if(Date::toDays(todayDate)-Date::toDays(d.lastDonation)<90){
                    continue;
                }
            }
            matches.push_back(d);
        }
        if(printOut){
            if(matches.empty()){
                cout<<"No matching donors found."<<endl;
            }else{
                cout<<"Potential compatible donors (verify medically):"<<endl;
                for(auto& d:matches){
                    d.print();
                    cout<<"--------------------"<<endl;
                }
            }
        }
        return matches;
    }
};
class DonorResponse{
public:
    int donorId,reqId;
    string response;
    DonorResponse(int dId,int rId,string resp){
        donorId=dId;
        reqId=rId;
        response=resp;
    }
    void saveToFile(const string& filename="responses.txt"){
        ofstream file(filename,ios::app);
        if(!file){
            cout<<"Error opening file!"<<endl;
            return;
        }
        file<<donorId<<"|"<<reqId<<"|"<<response<<"\n";
        file.close();
        if(toLowerStr(response)=="accepted"){
            vector<BloodRequest> reqs=BloodRequest::loadRequests();
            for(auto& r:reqs){
                if(r.reqId==reqId&&!r.isClosed()){
                    r.status="Donor Contacted";
                }
            }
            BloodRequest::saveAll(reqs);
        }
        cout<<"Donor response saved."<<endl;
    }
};
class DonationRecord{
public:
    int donorId,reqId,units;
    string bloodGroup,date;
    DonationRecord(int dId,int rId,string bg,string dt,int u){
        donorId=dId;
        reqId=rId;
        bloodGroup=bg;
        date=dt;
        units=u;
    }
    static int sumUnits(const vector<DonationRecord>& list,int n){
        if(n<=0){
            return 0;
        }
        return list[n-1].units+sumUnits(list,n-1);
    }
    static void recordDonation(int dId,int rId,string bg,string dt,int units){
        bg=toUpperStr(bg);
        if(!validGroup(bg)){
            cout<<"Invalid blood group!"<<endl;
            return;
        }
        if(!Date::isValidStr(dt)){
            cout<<"Invalid donation date!"<<endl;
            return;
        }
        if(units<=0){
            cout<<"Units must be greater than 0!"<<endl;
            return;
        }
        vector<Donor> donors=Donor::loadDonors();
        int idx=-1;
        for(int i=0;i<(int)donors.size();i++){
            if(donors[i].id==dId){
                idx=i;
                break;
            }
        }
        if(idx==-1){
            cout<<"Donor not found!"<<endl;
            return;
        }
        if(donors[idx].lastDonation!="Never"&&Date::isValidStr(donors[idx].lastDonation)){
            if(Date::toDays(dt)-Date::toDays(donors[idx].lastDonation)<90){
                cout<<"Donor inside 90-day interval: not eligible yet."<<endl;
                return;
            }
        }
        ofstream file("donations.txt",ios::app);
        file<<dId<<"|"<<rId<<"|"<<bg<<"|"<<dt<<"|"<<units<<"\n";
        file.close();
        donors[idx].lastDonation=dt;
        Donor::saveAll(donors);
        BloodInventory::addStock(bg,units);
        cout<<"Donation recorded and inventory updated."<<endl;
    }
    static vector<DonationRecord> loadDonations(const string& filename="donations.txt"){
        vector<DonationRecord> list;
        ifstream file(filename);
        if(!file){
            return list;
        }
        string line;
        while(getline(file,line)){
            if(line.empty()){
                continue;
            }
            stringstream ss(line);
            string dStr,rStr,bg,dt,uStr;
            getline(ss,dStr,'|');
            getline(ss,rStr,'|');
            getline(ss,bg,'|');
            getline(ss,dt,'|');
            getline(ss,uStr,'|');
            try{
                list.push_back(DonationRecord(stoi(dStr),stoi(rStr),bg,dt,stoi(uStr)));
            }catch(...){}
        }
        return list;
    }
};
class FileManager{
public:
    static void writeStr(ofstream& f,string s){
        int n=s.size();
        f.write((char*)&n,sizeof(n));
        f.write(s.c_str(),n);
    }
    static string readStr(ifstream& f){
        int n=0;
        f.read((char*)&n,sizeof(n));
        if(n<0||n>10000){
            return "";
        }
        string s(n,' ');
        f.read(&s[0],n);
        return s;
    }
    static void saveBinary(){
        vector<Donor> donors=Donor::loadDonors();
        vector<BloodRequest> reqs=BloodRequest::loadRequests();
        vector<DonationRecord> dons=DonationRecord::loadDonations();
        BloodInventory::loadInventory();
        ofstream f("data.bin",ios::binary);
        if(!f){
            cout<<"Cannot open data.bin for writing."<<endl;
            return;
        }
        int n=donors.size();
        f.write((char*)&n,sizeof(n));
        for(auto& d:donors){
            f.write((char*)&d.id,sizeof(d.id));
            f.write((char*)&d.age,sizeof(d.age));
            writeStr(f,d.name);
            writeStr(f,d.bloodgroup);
            writeStr(f,d.contact);
            writeStr(f,d.location);
            int av=d.available?1:0;
            f.write((char*)&av,sizeof(av));
            writeStr(f,d.lastDonation);
        }
        n=reqs.size();
        f.write((char*)&n,sizeof(n));
        for(auto& r:reqs){
            f.write((char*)&r.reqId,sizeof(r.reqId));
            writeStr(f,r.requester);
            writeStr(f,r.bloodgroup);
            f.write((char*)&r.units,sizeof(r.units));
            writeStr(f,r.status);
            writeStr(f,r.urgency);
        }
        n=dons.size();
        f.write((char*)&n,sizeof(n));
        for(auto& x:dons){
            f.write((char*)&x.donorId,sizeof(x.donorId));
            f.write((char*)&x.reqId,sizeof(x.reqId));
            writeStr(f,x.bloodGroup);
            writeStr(f,x.date);
            f.write((char*)&x.units,sizeof(x.units));
        }
        int stk[8]={a,b,an,bn,ab,abn,o,on};
        for(int i=0;i<8;i++){
            f.write((char*)&stk[i],sizeof(stk[i]));
        }
        f.close();
        cout<<"Saved to data.bin successfully."<<endl;
    }
    static void loadBinary(){
        ifstream f("data.bin",ios::binary);
        if(!f){
            cout<<"data.bin not found!"<<endl;
            return;
        }
        int n=0;
        f.read((char*)&n,sizeof(n));
        vector<Donor> donors;
        for(int i=0;i<n;i++){
            int did,dag,dav;
            f.read((char*)&did,sizeof(did));
            f.read((char*)&dag,sizeof(dag));
            string nm=readStr(f);
            string bg=readStr(f);
            string cnt=readStr(f);
            string loc=readStr(f);
            f.read((char*)&dav,sizeof(dav));
            string last=readStr(f);
            donors.push_back(Donor(did,dag,nm,bg,cnt,loc,dav==1,last));
        }
        f.read((char*)&n,sizeof(n));
        vector<BloodRequest> reqs;
        for(int i=0;i<n;i++){
            int rid,ru;
            f.read((char*)&rid,sizeof(rid));
            string rname=readStr(f);
            string rbg=readStr(f);
            f.read((char*)&ru,sizeof(ru));
            string rst=readStr(f);
            string rurg=readStr(f);
            reqs.push_back(BloodRequest(rid,rname,rbg,ru,rst,rurg));
        }
        f.read((char*)&n,sizeof(n));
        vector<DonationRecord> dons;
        for(int i=0;i<n;i++){
            int did,rid,du;
            f.read((char*)&did,sizeof(did));
            f.read((char*)&rid,sizeof(rid));
            string bg=readStr(f);
            string dt=readStr(f);
            f.read((char*)&du,sizeof(du));
            dons.push_back(DonationRecord(did,rid,bg,dt,du));
        }
        int stk[8]={0};
        for(int i=0;i<8;i++){
            f.read((char*)&stk[i],sizeof(stk[i]));
        }
        a=stk[0];b=stk[1];an=stk[2];bn=stk[3];
        ab=stk[4];abn=stk[5];o=stk[6];on=stk[7];
        f.close();
        cout<<"Loaded from data.bin: "<<donors.size()<<" donors, "
            <<reqs.size()<<" requests, "<<dons.size()<<" donations."<<endl;
    }
};
class ReportGenerator{
public:
    static void showReports(){
        int repChoice;
        cout<<"1. Filter by Urgency"<<endl;
        cout<<"2. Donor History"<<endl;
        cout<<"3. Inventory & Total Units"<<endl;
        cout<<"4. Unmatched Requests"<<endl;
        cout<<"Choose report : ";
        cin>>repChoice;
        switch(repChoice){
            case 1:{
                string urg;
                cout<<"Enter Urgency (Normal/Urgent/Emergency) : ";
                cin>>urg;
                vector<BloodRequest> reqs=BloodRequest::loadRequests();
                int cnt=0;
                for(auto& r:reqs){
                    if(toLowerStr(r.urgency)==toLowerStr(urg)){
                        r.print();
                        cout<<"--------------------"<<endl;
                        cnt++;
                    }
                }
                cout<<"Matching requests: "<<cnt<<endl;
                break;
            }
            case 2:{
                int dId;
                cout<<"Enter Donor Id : ";
                cin>>dId;
                vector<DonationRecord> dons=DonationRecord::loadDonations();
                vector<DonationRecord> hist;
                for(auto& x:dons){
                    if(x.donorId==dId){
                        hist.push_back(x);
                    }
                }
                sort(hist.begin(),hist.end(),[](const DonationRecord& x,const DonationRecord& y){
                    return Date::toDays(x.date)<Date::toDays(y.date);
                });
                if(hist.empty()){
                    cout<<"No donation history for this donor."<<endl;
                }else{
                    for(auto& x:hist){
                        cout<<x.date<<" | Req "<<x.reqId<<" | "<<x.bloodGroup<<" | "<<x.units<<" units"<<endl;
                    }
                }
                break;
            }
            case 3:{
                BloodInventory inv;
                inv.displayInventory();
                vector<DonationRecord> dons=DonationRecord::loadDonations();
                cout<<"Total donated units (recursive) : "<<DonationRecord::sumUnits(dons,dons.size())<<endl;
                break;
            }
            case 4:{
                string today;
                cout<<"Enter Today Date (dd-mm-yyyy) : ";
                cin>>today;
                vector<BloodRequest> reqs=BloodRequest::loadRequests();
                cout<<"Unmatched pending requests:"<<endl;
                for(auto& r:reqs){
                    if(r.isPending()&&MatchingService::findCompatibleDonors(r.bloodgroup,today,false).empty()){
                        r.print();
                        cout<<"--------------------"<<endl;
                    }
                }
                break;
            }
            default:{
                cout<<"Invalid report choice."<<endl;
                break;
            }
        }
    }
};
class BloodDonorSystem{
public:
    static void allocateStock(int rId){
        vector<BloodRequest> reqs=BloodRequest::loadRequests();
        int idx=-1;
        for(int i=0;i<(int)reqs.size();i++){
            if(reqs[i].reqId==rId){
                idx=i;
                break;
            }
        }
        if(idx==-1){
            cout<<"Request not found!"<<endl;
            return;
        }
        if(reqs[idx].isClosed()){
            cout<<"Cancelled and Fulfilled requests cannot be updated."<<endl;
            return;
        }
        int need=reqs[idx].units;
        int have=BloodInventory::getStock(reqs[idx].bloodgroup);
        if(have>=need){
            BloodInventory::useStock(reqs[idx].bloodgroup,need);
            reqs[idx].status="Fulfilled";
            cout<<"Stock allocated. Request Fulfilled!"<<endl;
        }else if(have==0){
            cout<<"Zero stock available. Request stays "<<reqs[idx].status<<endl;
        }else{
            cout<<"Insufficient stock: only "<<have<<" available for "<<need<<" needed."<<endl;
            string ans;
            cout<<"Offer partial allocation? (y/n) : ";
            cin>>ans;
            if(toLowerStr(ans)=="y"){
                BloodInventory::useStock(reqs[idx].bloodgroup,have);
                reqs[idx].status="Partially Fulfilled";
                cout<<"Partial allocation done. Status: Partially Fulfilled"<<endl;
            }else{
                cout<<"Allocation rejected."<<endl;
            }
        }
        BloodRequest::saveAll(reqs);
    }
    static void cancelRequest(int rId){
        vector<BloodRequest> reqs=BloodRequest::loadRequests();
        int idx=-1;
        for(int i=0;i<(int)reqs.size();i++){
            if(reqs[i].reqId==rId){
                idx=i;
                break;
            }
        }
        if(idx==-1){
            cout<<"Request not found!"<<endl;
            return;
        }
        if(reqs[idx].status=="Fulfilled"){
            cout<<"Fulfilled request cannot be cancelled."<<endl;
            return;
        }
        reqs[idx].status="Cancelled";
        BloodRequest::saveAll(reqs);
        cout<<"Request cancelled."<<endl;
    }
};
int main(){
    int choice=0;
    do{
        cout<<"==================================================="<<endl;
        cout<<"BLOOD DONATION MANAGEMENT SYSTEM"<<endl;
        cout<<"==================================================="<<endl;
        cout<<"1. Register Donor"<<endl;
        cout<<"2. Search Donor"<<endl;
        cout<<"3. Register requester"<<endl;
        cout<<"4. Request Search"<<endl;
        cout<<"5. Blood Compatability"<<endl;
        cout<<"6. Find compactible donors"<<endl;
        cout<<"7. Donor Response"<<endl;
        cout<<"8. Record Donation + Update Inventory"<<endl;
        cout<<"9. Allocate Stock to Request"<<endl;
        cout<<"10. Cancel Request"<<endl;
        cout<<"11. Reports - Urgency / History / Inventory / Unmatched"<<endl;
        cout<<"12. Show Inventory"<<endl;
        cout<<"13. Binary Save/Load Test"<<endl;
        cout<<"14. Exit"<<endl;
        cout<<"Enter choice : ";
        if(!(cin>>choice)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            choice=0;
        }
        switch(choice){
            case 1:{
                if(getdetails()){
                    Donor d(id,age,name,bloodgroup,contact,location);
                    d.saveToFile();
                }
                break;
            }
            case 2:{
                SearchDonor s;
                int searchId;
                cout<<"Enter Donor ID : ";
                cin>>searchId;
                s.searchById(searchId);
                break;
            }
            case 3:{
                getRequestDetails();
                if(validUnits(reqUnits)){
                    BloodRequest r(reqId,requester,reqGroup,reqUnits,"Submitted",reqUrgency);
                    r.saveToFile();
                }
                break;
            }
            case 4:{
                int reqid;
                do{
                    cout<<"Enter Requester Id to search : ";
                    cin>>reqid;
                }while(!searchRequesterById("requests.txt",reqid));
                break;
            }
            case 5:{
                string reciptantGrp;
                cout<<"Enter Reciptant Blood Group : ";
                cin>>reciptantGrp;
                CompatibilityService::displayDetails(reciptantGrp);
                break;
            }
            case 6:{
                string g,dt;
                cout<<"Enter Reciptant Blood Group : ";
                cin>>g;
                cout<<"Enter Today Date (dd-mm-yyyy) : ";
                cin>>dt;
                MatchingService::findCompatibleDonors(g,dt);
                break;
            }
            case 7:{
                int dId,rId;
                string resp;
                cout<<"Enter Donor Id : ";
                cin>>dId;
                cout<<"Enter Request Id : ";
                cin>>rId;
                cout<<"Response (Accepted/Declined) : ";
                cin>>resp;
                DonorResponse(dId,rId,resp).saveToFile();
                break;
            }
            case 8:{
                int dId,rId,units;
                string date,bg;
                cout<<"Enter donor Id : ";
                cin>>dId;
                cout<<"Enter Request Id (0 for none) : ";
                cin>>rId;
                cout<<"Enter Blood Group : ";
                cin>>bg;
                cout<<"Enter Date (dd-mm-yyyy) : ";
                cin>>date;
                cout<<"Enter Units donated : ";
                cin>>units;
                DonationRecord::recordDonation(dId,rId,bg,date,units);
                break;
            }
            case 9:{
                int rId;
                cout<<"Enter Request Id to allocate stock : ";
                cin>>rId;
                BloodDonorSystem::allocateStock(rId);
                break;
            }
            case 10:{
                int rId;
                cout<<"Enter Request Id to cancel : ";
                cin>>rId;
                BloodDonorSystem::cancelRequest(rId);
                break;
            }
            case 11:{
                ReportGenerator::showReports();
                break;
            }
            case 12:{
                BloodInventory inv;
                inv.displayInventory();
                break;
            }
            case 13:{
                FileManager::saveBinary();
                FileManager::loadBinary();
                break;
            }
            case 14:{
                cout<<"Exiting..."<<endl;
                break;
            }
            default:{
                cout<<"Invalid choice! Enter 1 to 14."<<endl;
                break;
            }
        }
    }while(choice!=14);
    return 0;
}