#include "market.h"
#include <fstream>
#include<string>
#include<iostream>
#include<vector>
#include<sstream>
using namespace std;

#ifndef MURMURHASH2_H
#define MURMURHASH2_H
#include<vector>
#include <cstdint>
using namespace std;
long long int money=0;
long long int tradees=0;
long long int shares=0;
struct brk{
    string name;
    long long int sold=0;
    long long int buy=0;
    int val=0;
};
std::vector<brk*> brokername;
void outp(string trade,long long int val1,int brk1,int brk2,long long int val){
    money=money+val1*val;
    tradees++;
    shares+=val1;
    cout<<(brokername[brk1]->name)<<" purchased "<<val1<<" share of"<<trade<<" from "<<brokername[brk2]->name<<" for $"<<val<<"/share"<<endl;
}
uint32_t MurmurHash2(const void *key, int len, uint32_t seed) {
    const uint32_t m = 0x5bd1e995;
    const int r = 24;
    uint32_t h = seed ^ len;

    const unsigned char *data = (const unsigned char *)key;

    while (len >= 4) {
        uint32_t k = *(uint32_t *)data;

        k *= m;
        k ^= k >> r;
        k *= m;

        h *= m;
        h ^= k;

        data += 4;
        len -= 4;
    }

    switch (len) {
        case 3:
            h ^= data[2] << 16;
        case 2:
            h ^= data[1] << 8;
        case 1:
            h ^= data[0];
            h *= m;
    }

    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    h=h%50000;
    return h;
}

#endif  // MURMURHASH2_H
std::vector<std::string> splits(std::string &input) {
    std::vector<std::string> line;
    int c = 0;
    string word = "";

    for (int i = 0; i < input.size(); i++) {
        if (input[i] == ' ' && i + 1 < input.size() && (!std::isdigit(input[i + 1]) && input[i+1]!='-')) {
            if (!word.empty()) {
                line.push_back(word);
                // cout<<"word "<<word<<endl;
                word = "";
            }
        } else {
            word += input[i];
        }
    }
    string word1="";
    string word2="";
    for(int i=0;i<word.size();i++){
        if(word[i]==' '){
            word1=word2;
            word2="";
        }
        else{
            word2+=word[i];
        }
    }
    word="";
    if(word2.size()!=0){
    for(int i=0;i<word2.size();i++){
        word=word+word2[i];
    }
    word2=word;}
    // cout<<word2<<"//"<<word2.size()<<"size";
    if (!word1.empty() && !word2.empty()) {
        // cout<<word1<<endl;
        // cout<<word2<<endl;
        line.push_back(word1);
        line.push_back(word2);
    }
    
    return line;
}

std::vector<std::vector<std::string>> splitString(const std::string &input) {
    std::vector<std::vector<std::string>> result;
    string inp = "";
    vector<string> line;

    for (int i = 3; i < input.size(); i++) {
        if(input[i+1]=='!'){
            break;
        }
        if (input[i] == '\n') {
            line = splits(inp);
            inp = "";
            if(line.size()!=0)
            result.push_back(line);
        } else {
            inp += input[i];
        }
    }
    // cout<<input[input.size()-32]<<"   input.size() - 31                  njjj";

    // Handle the last line
    if (!inp.empty()) {
        line = splits(inp);
        result.push_back(line);
    }

    return result;
}

struct single{
    public:
    int index_e=-1;
    int index_v=-1;
    int start;
    int end;
    int value;
    int quantity;
    int bkname;//may need to change;
    string dealer;
};
struct node
    {
        public:
        int tp;
        std::vector<single*> end;//sorted by expiry time
        std::vector<single*> price;//sorted by best sell price
        void insert(std::vector<single*> &end,single *nt){
            int i=end.size();
            nt->index_e=i;
            end.push_back(nt);

            while(i>0){
                if(end[(i-1)/2]->end>end[i]->end){
                    single *t=end[(i-1)/2];
                    end[(i-1)/2]=end[i];
                    end[i]=t;
                    swap(end[i]->index_e,end[(i-1)/2]->index_e);
                    i=(i-1)/2;
                }
                else{
                    break;
                }
            }

        }
        


        void heapify(std::vector<single*> &end,int i){
            int c;
            //cout<<"dhvanil1"<<endl;
            if(2*i+1<end.size() && 2*i+2<end.size())
            {   
                //cout<<"111"<<endl;
                if(end[i]->end<=end[2*i+1]->end && end[i]->end<=end[2*i+2]->end){
                    return;
                }
                
                else if(end[i]->end>=end[2*i+2]->end && end[2*i+2]->end<=end[2*i+1]->end){
                    c=2*i+2;
                }
                else if(end[i]->end>=end[2*i+1]->end && end[2*i+1]->end<=end[2*i+2]->end){
                    c=2*i+1;
                }
                else{return;}
            }
            else if(2*i+1<end.size())
            {   //cout<<"221"<<endl;
                    if(end[i]->end<=end[2*i+1]->end){
                    return;
                }
                else{
                    //cout<<"222"<<endl;
                    c=2*i+1;
                }

            }
            else{
                //cout<<"333"<<endl;
                return;
            }
            single*dk=end[c];
            end[c]=end[i];
            end[i]=dk;
            // swap(end[c],end[i]);
            //cout<<"niv11"<<endl;
            swap(end[i]->index_e,end[c]->index_e);
            heapify(end,c);
            //cout<<"niv22"<<endl;
        
        }

    void deletemin(std::vector<single*> &end){
        delete_midp(price,end[0]->index_v);
        //cout<<"delete"<<endl;
        swap(end[0],end[end.size()-1]);
        swap(end[0]->index_e,end[end.size()-1]->index_e);
        // delete  end[end.size()-1];
        //cout<<"delete2"<<endl;
        end.pop_back();
        //cout<<"delete3"<<endl;
        heapify(end,0);
        //cout<<"delete4"<<endl;
    }
    void delete_mid(std::vector<single*> &end, int index){
        swap(end[index],end[end.size()-1]);
        swap(end[index]->index_e,end[end.size()-1]->index_e);
        // delete  end[end.size()-1];
        end.pop_back();

         while(index>0){
                if(end[(index-1)/2]->end>end[index]->end){
                    single* t=end[(index-1)/2];
                    end[(index-1)/2]=end[index];
                    end[index]=t;
                    swap(end[index]->index_e,end[(index-1)/2]->index_e);
                    index=(index-1)/2;
                }
                else{break;}
            }
        //cout<<"error";
        heapify(end, index);

    }

    void insertp(std::vector<single*> &price,single *nt){
        int i=price.size();
        nt->index_v=i;
        price.push_back(nt);
        while(i>0){
            if(price[(i-1)/2]->value*tp>price[i]->value*tp){
                single* t=price[(i-1)/2];
                price[(i-1)/2]=price[i];
                price[i]=t;
                swap(price[i]->index_v,price[(i-1)/2]->index_v);
                i=(i-1)/2;
            }
            else if(price[(i-1)/2]->value*tp==price[i]->value*tp && price[(i-1)/2]->start>price[i]->start){
                swap(price[(i-1)/2],price[i]);
                swap(price[i]->index_v,price[(i-1)/2]->index_v);
                i=(i-1)/2;
            }
            else if(price[(i-1)/2]->value*tp==price[i]->value*tp && price[(i-1)/2]->start==price[i]->start && price[(i-1)/2]->dealer>=price[i]->dealer){
                swap(price[(i-1)/2],price[i]);
                swap(price[i]->index_v,price[(i-1)/2]->index_v);
                i=(i-1)/2;
            }
            else{
                break;
            }
        }
        }
            // a<=b   2
            //a<b 1
        int cmpare(single *a, single* b){

            if(a->value*tp<b->value*tp){
                return 1;
            }
            else{ 
                if(a->value==b->value && a->start<b->start){
                    return 1;
                }
                else if(a->value==b->value && a->start==b->start && a->dealer.compare(b->dealer)<=0 ){
                    return 1;
                }
                else{
                    return 0;
                }
                }
        }

        void heapifyp(std::vector<single*> &price,int i){
            //cout<<"heappp"<<endl;
            int c;
            if(2*i+1<price.size() && 2*i+2<price.size()){
                //cout<<"111111111";
            if(cmpare(price[i],price[2*i+1])==1 && cmpare(price[i],price[2*i+2])==1){
            //cout<<"heapppreturn";
                return;
            }
            else if(cmpare(price[2*i+1],price[i])==1 && cmpare(price[2*i+1],price[2*i+2])==1){
                c=2*i+1;
            }
            else if(cmpare(price[2*i+2],price[2*i+1])==1 && cmpare(price[2*i+2],price[i])==1){
                c=2*i+2;
            }
            else{return;}
            }
            else if(2*i+1<price.size()){
                if(cmpare(price[i],price[2*i+1])==1){
                return;
            }
            else{c=2*i+1;}
            }
            else{return;}
            swap(price[c],price[i]);
            swap(price[i]->index_v,price[c]->index_v);
            heapifyp(price,c);
        
        }

    void deletemax(std::vector<single*> &price){
   
        delete_mid(end,price[0]->index_e);
        //cout<<"returnkiya"<<endl;
        swap(price[0],price[price.size()-1]);
        swap(price[0]->index_v,price[price.size()-1]->index_v);
        // delete [] price[price.size()-1];
        price.pop_back();
        heapifyp(price,0);

    }
    void delete_midp(std::vector<single*> &price, int i){

        if(price[i]!=NULL){
        swap(price[i],price[price.size()-1]);

        swap(price[i]->index_v,price[price.size()-1]->index_v);
        // delete [] price[price.size()-1];    

        
        price.pop_back();
                while(i>0){
            if(price[(i-1)/2]->value*tp>price[i]->value*tp){
                single *t=price[(i-1)/2];
                price[(i-1)/2]=price[i];
                price[i]=t;
                swap(price[i]->index_v,price[(i-1)/2]->index_v);
                i=(i-1)/2;
            }
            else if(price[(i-1)/2]->value*tp==price[i]->value*tp && price[(i-1)/2]->start>price[i]->start){
                swap(price[(i-1)/2],price[i]);
                swap(price[i]->index_v,price[(i-1)/2]->index_v);
                i=(i-1)/2;
            }
            else if(price[(i-1)/2]->value*tp==price[i]->value*tp && price[(i-1)/2]->start==price[i]->start && price[(i-1)/2]->dealer>price[i]->dealer){
                swap(price[(i-1)/2],price[i]);
                swap(price[i]->index_v,price[(i-1)/2]->index_v);
                i=(i-1)/2;
            }
            else{break;}
        }
        heapifyp(price, i);}
        else{
        }

    }

        /* data */
        void update(int time){
            // removing elements from top of priority queue of end and correspontding element from price
            while(end.size()>0 && end[0]->end<time){
                //cout<<"nibvgv"<<endl;
            ////cout<<end.size()<<endl;
                deletemin(end);
                //cout<<"niv2"<<endl;
            }
            //cout<<"dhv"<<endl;
            //cout<<"exit"<<endl;
        }
    };

    struct trade{
        std::vector<string> nme;
        node* sell=new node;

        // sell->tp=0;
        node* buy=new node;
        trade(){
            // tp ulta kar rha hu
           sell->tp=1;
           buy->tp=-1;
        }
        void checktrade(string buff,int cptprice){
    
            while (sell->price.size()!=0 && buy->price.size()!=0 && sell->price[0]->value<=buy->price[0]->value)
            {
                int vali=0;
                /* code */
                if(sell->price[0]->value==cptprice){
                    vali=buy->price[0]->value;
                }
                else{
                    vali=sell->price[0]->value;
                }

            if(sell->price[0]->quantity>buy->price[0]->quantity){
                //cout<<"niv1"<<endl;
                outp(buff,buy->price[0]->quantity,buy->price[0]->bkname,sell->price[0]->bkname,vali);
                brokername[buy->price[0]->bkname]->buy+=buy->price[0]->quantity;
                brokername[sell->price[0]->bkname]->sold+=buy->price[0]->quantity;
                brokername[sell->price[0]->bkname]->val+=vali*buy->price[0]->quantity;
                brokername[buy->price[0]->bkname]->val+=-1*vali*buy->price[0]->quantity;
                sell->price[0]->quantity-=buy->price[0]->quantity;
                buy->deletemax(buy->price);

            }
            else if(sell->price[0]->quantity<buy->price[0]->quantity){
                  //cout<<"niv2"<<endl;
                outp(buff,sell->price[0]->quantity,buy->price[0]->bkname,sell->price[0]->bkname,vali);
                brokername[buy->price[0]->bkname]->buy+=sell->price[0]->quantity;
                brokername[sell->price[0]->bkname]->sold+=sell->price[0]->quantity;
                brokername[sell->price[0]->bkname]->val+=vali*sell->price[0]->quantity;
                brokername[buy->price[0]->bkname]->val+=-1*vali*sell->price[0]->quantity;

                buy->price[0]->quantity-=sell->price[0]->quantity;
                sell->deletemax(sell->price);
            }
            else{
                
                outp(buff,sell->price[0]->quantity,buy->price[0]->bkname,sell->price[0]->bkname,vali);
                brokername[buy->price[0]->bkname]->buy+=sell->price[0]->quantity;
                brokername[sell->price[0]->bkname]->sold+=sell->price[0]->quantity;
                brokername[sell->price[0]->bkname]->val+=vali*sell->price[0]->quantity;
                brokername[buy->price[0]->bkname]->val+=-1*vali*sell->price[0]->quantity;

                sell->deletemax(sell->price);
                buy->deletemax(buy->price);
            //cout<<1111111111<<endl;
                return;
            }
            }
            //cout<<"exit"<<endl;
            
        }
    };
void debugg(vector<single*> vec){
    for(int i=0;i<vec.size();i++){
    
        cout<<"start "<<vec[i]->start<<" value "<<vec[i]->value<<" quantity "<<vec[i]->quantity<<" bkname "<<brokername[vec[i]->bkname]->name<<" end "<<vec[i]->end<<endl;
    }
}
void outpp(){
    cout<<"---End of Day---"<<endl;
    cout<<"Total Amount of Money Transferred: $"<<money<<endl;
    cout<<"Number of Completed Trades: "<<tradees<<endl;
    cout<<"Number of Shares Traded: "<<shares<<endl;
    for(int i=0;i<brokername.size();i++){
        cout<<brokername[i]->name<<" bought "<<brokername[i]->buy<<" and sold "<<brokername[i]->sold<<" for a net transfer of $"<<brokername[i]->val<<endl;
    }
}
market::market(int argc, char** argv)
{
    
	

}

void market::start()
{
	std::ifstream inputFile("output.txt");

    // Read the entire content of the file into a string
    std::string message;
    std::string line;
    while (std::getline(inputFile, line)) {
        message += line + '\n'; // Add each line to the message with a newline character
    }

    // Close the file
    inputFile.close();

   std::vector<std::vector<std::string>> finmessage=splitString(message);

    // cout<<message;
    // for(int i=0;i<finmessage.size();i++){
    //     for(int j=0;j<finmessage[i].size();j++){
    //         // cout<<"i"<<i<<" "<<"j"<<j<<"***";
    //         cout<<finmessage[i][j]<<"***";
    //     }
    //     cout<<endl;
    // }

 std::vector<trade*> arr[50000];

 int time=0;
 int time2=0;

// for(int i=0;i<finmessage.size();i++){
//     vector<int> ic;
//     for(int j=3;j<finmessage[i].size()-3;j++){
//         if(!isdigit(finmessage[i][j][0]) && j+1<finmessage.size()-3){
//             if(isdigit(finmessage[i][j+1][0])){
//                 finmessage[i][j]+=finmessage[i][j+1];
//                 ic.push_back(j+1);
//             }
//         }
//     }
//     for(int k=0;k<ic.size();k++){

//     }
// }


// for(int i=0;i<finmessage.size();i++){
//     for(int j=0;j<finmessage[i].size();j++){
//         cout<<finmessage[i][j]<<" ";
//     }
//     cout<<"\n";
// }
 for(int i=0;i<finmessage.size();i++){
    time2++;    // cout<<time<<1<<" "<<finmessage[i][0]<<endl;
    if(time!=stoi(finmessage[i][0])){
        // cout<<time<<2<<endl;
        time=stoi(finmessage[i][0]);
    }
    string buff="";
    
    int tmp=0;
    for(int j=3;j<finmessage[i].size()-3;j++){
        buff=buff+" "+finmessage[i][j];
        tmp+=MurmurHash2(finmessage[i][j].c_str(),finmessage[i][j].length(),1);
    }
    tmp=tmp%50000;
    int check=0;
    // int check=finmessage[i].size()-6;
    bool d=1;
    int jam=0;
    for(;jam<brokername.size();jam++){
        if(brokername[jam]->name==finmessage[i][1]){
            d=0;
            break;
        }
    }
    if(d==1){
        brk *a=new brk;
        a->name=finmessage[i][1];
        brokername.push_back(a);
    }
    bool c=1;
    int j=0;
    for(;j<arr[tmp].size();j++){
        check=0;
        for(int k=3;k<finmessage[i].size()-3;k++){
            for(int l=0;l<arr[tmp][j]->nme.size();l++){
            if(arr[tmp][j]->nme[l]==finmessage[i][k]){
                check++;
            }
            }
        if(check==finmessage[i].size()-6 && arr[tmp][j]->nme.size()==check){
            break;
        }
        }
        if(check==finmessage[i].size()-6)//check if trade already exists
        {   
            single *tk=new single;
            // cout<<time<<3<<endl;
            tk->start=time2;
            //  end me expiry +intialise
            // cout<<time<<" "<<finmessage[i][finmessage[i].size()-1]<<"hemlp"<<endl;
            // cout<<time<<4<<endl;
            if(stoi(finmessage[i][finmessage[i].size()-1])!=-1){
            // cout<<"iy"<<endl;
        // cout<<time<<5<<endl;
            tk->end=stoi(finmessage[i][0])+stoi(finmessage[i][finmessage[i].size()-1]);
            }
            else{
                tk->end=1000000000;
            }
            tk->bkname=jam;
            tk->dealer=finmessage[i][1];
            string gmc="";
            for(int lam=1;lam<finmessage[i][finmessage[i].size()-2].size();lam++){
                gmc=gmc+finmessage[i][finmessage[i].size()-2][lam];
            }
            tk->quantity=stoi(gmc);
            gmc="";
            for(int lam=1;lam<finmessage[i][finmessage[i].size()-3].size();lam++){
                gmc=gmc+finmessage[i][finmessage[i].size()-3][lam];
            }
            // cout<<time<<7<<endl;
            tk->value=stoi(gmc);
            if(finmessage[i][2]=="BUY"){
                arr[tmp][j]->buy->insert(arr[tmp][j]->buy->end,tk);
                arr[tmp][j]->buy->insertp(arr[tmp][j]->buy->price,tk);
            }
            if(finmessage[i][2]=="SELL"){
                arr[tmp][j]->sell->insert(arr[tmp][j]->sell->end,tk);
                arr[tmp][j]->sell->insertp(arr[tmp][j]->sell->price,tk);

            }
            //cout<<"insert done"<<endl;
            //cout<<"Sfs"<<endl;
            // //cout<<arr[tmp][j]->sell->end[0]->end<<" "<<buff<<endl;
            // cout<<time<<endl;
            arr[tmp][j]->sell->update(time);
            //cout<<"1 done"<<endl;
            // cout<<"iiuhih"<<endl;

            arr[tmp][j]->buy->update(time);
            // cout<<"2 done"<<endl;
            // cout<<time<<" jcjbuy "<<arr[tmp][j]->buy->end.size()<<" "<<arr[tmp][j]->buy->price.size()<<" "<<buff<<" sell "<<arr[tmp][j]->sell->end.size()<<arr[tmp][j]->sell->price.size()<<" niv"<<endl;
            // debugg(arr[tmp][j]->sell->end);
            // cout<<endl<<"sell end"<<endl;
            // debugg(arr[tmp][j]->buy->end);
            // cout<<endl<<"buy end"<<endl;
            // debugg(arr[tmp][j]->sell->price);
            // cout<<endl<<"sell price"<<endl;
            // debugg(arr[tmp][j]->buy->price);
            // cout<<endl<<"buy price"<<endl;
            // cout<<"\n\n\n";
            // cout<<arr[tmp][j]->sell->end[0].end<<" "<<buff<<" "<<time<<endl;
            c=0;
            // trade* newtrade;
            // newtrade->nme=buff;
            // arr[tmp][j].push_back(newtrade);


            //update the array to remove expired trade
            //add the single element here

            //check if trade possible
            // cout<<time<<" before trade buy "<<arr[tmp][j]->buy->end.size()<<" "<<arr[tmp][j]->buy->price.size()<<" "<<buff<<" sell "<<arr[tmp][j]->sell->end.size()<<arr[tmp][j]->sell->price.size()<<" niv"<<endl;
            arr[tmp][j]->checktrade(buff,tk->value);
            //cout<<"checktradedone"<<endl;
            // cout<<time<<" buy "<<arr[tmp][j]->buy->end.size()<<" "<<arr[tmp][j]->buy->price.size()<<" "<<buff<<" sell "<<arr[tmp][j]->sell->end.size()<<arr[tmp][j]->sell->price.size()<<" niv"<<endl;
            // cout<<endl;
        }
    }
    if(c==1)//else
    {
        //cout<<"new"<<endl;
        trade* newtrade=new trade;
        vector<string> idk;
        for(int b=3;b<finmessage[i].size()-3;b++){
            idk.push_back(finmessage[i][b]);
        }
        newtrade->nme=idk;
        // bufv.push_back(newtrade);
        arr[tmp].push_back(newtrade);

            single *tk=new single;
            // cout<<time<<8<<endl;
            tk->start=stoi(finmessage[i][0]);
            //  end me expiry +intialise
            // cout<<time<<"hem;p"<<finmessage[i][finmessage[i].size()-1]<<endl;
            if(stoi(finmessage[i][finmessage[i].size()-1])!=-1){

            tk->end=stoi(finmessage[i][0])+stoi(finmessage[i][finmessage[i].size()-1]);
            }
            else{
            // cout<<"niv"<<endl;
                tk->end=1000000000;
            }
            tk->bkname=jam;
            tk->dealer=finmessage[i][1];
            string gmc="";
            for(int lam=1;lam<finmessage[i][finmessage[i].size()-2].size();lam++){
                gmc=gmc+finmessage[i][finmessage[i].size()-2][lam];
            }
            tk->quantity=stoi(gmc);
            gmc="";
            for(int lam=1;lam<finmessage[i][finmessage[i].size()-3].size();lam++){
                gmc=gmc+finmessage[i][finmessage[i].size()-3][lam];
            }
            tk->value=stoi(gmc);
            if(finmessage[i][2]=="BUY"){
                arr[tmp][j]->buy->insert(arr[tmp][j]->buy->end,tk);
                arr[tmp][j]->buy->insertp(arr[tmp][j]->buy->price,tk);
                // cout<<arr[tmp][0]->buy->price.size()<<endl;
            }
            if(finmessage[i][2]=="SELL"){
                arr[tmp][j]->sell->insert(arr[tmp][j]->sell->end,tk);
                arr[tmp][j]->sell->insertp(arr[tmp][j]->sell->price,tk);
            }
    }

 }
cout<<endl;
outpp();

}
