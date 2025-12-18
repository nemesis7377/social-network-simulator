#include "bits/stdc++.h"
using namespace std;
void __print(int x) {cerr << x;}
void __print(long x) {cerr << x;}
void __print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "true" : "false");}
template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(T t, V... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}
template <typename T, typename V>
void mdebug(map<T,vector<V>>m){
    for(auto x:m){
        cerr << x.F << " : [ " ;
        for(auto c:x.S)
            cerr << c << " ";
        cerr << "]"<<endl ;
    }
}
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
//#ifndef ONLINE_JUDGE
//#ifndef LOCAL
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
//#else
//#define debug(x...)
//#endif
//#pragma GCC optimize "trapv"
#define int long long 
#define ld long double 
#define ff first
#define ss second
const int mod=1e9+7;
const int MX=1e9;
int power(int n,int k){
    int r=1 ;
    for(int i=k;i>0;i/=2,n*=n){
        if(i%2==1){
            r*=n ;
        }    
    }    
    return r ;
}
struct Node{
    pair<int,string>key;
    Node* left;
    Node* right;
    int height;
    Node(pair<int,string>k):key(k),left(nullptr),right(nullptr),height(0){}
};

struct AVLTree{
    Node* root;
    int height(Node* N){
        if(N==nullptr){
            return -1;
        }
        return N->height;
    }
    Node* rightRotate(Node* y){
        Node* x=y->left;
        Node* T2=x->right;
        x->right=y;
        y->left=T2;
        y->height=max(height(y->left),height(y->right))+1;
        x->height=max(height(x->left),height(x->right))+1;
        return x;
    }
    Node* leftRotate(Node* y){
        Node* x=y->right;
        Node* T2=x->left;
        x->left=y;
        y->right=T2;
        y->height=max(height(y->left),height(y->right))+1;
        x->height=max(height(x->left),height(x->right))+1;
        return x;
    }
    int getBalance(Node* N){
        if(N==nullptr){
            return 0;
        }
        return height(N->left)-height(N->right);
    }
    Node* insertHelper(Node* node, pair<int,string>key){
        if(!node) return new Node(key);
        if(key.ff<node->key.ff){
            node->left=insertHelper(node->left,key);
        }
        else if(key.ff>node->key.ff){
            node->right=insertHelper(node->right,key);
        }
        else{
            return node;
        }
        node->height=max(height(node->left),height(node->right))+1;
    
        int balance=getBalance(node);
        if(balance>1&&key.ff<node->left->key.ff){
            return rightRotate(node);
        }
        if(balance<-1&&key.ff>node->right->key.ff){
            return leftRotate(node);
        }
        if(balance>1&&key.ff>node->left->key.ff){
            node->left=leftRotate(node->left);
            return rightRotate(node);
        }
        if(balance<-1&&key.ff<node->right->key.ff){
            node->right=rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    Node* maxval(Node* node){
        Node *current=node;
        while(current->right){
            current=current->right;
        }
        return current;
    }
    void allHelper(Node* node, vector<string>&result){
        if(!node) return;
        allHelper(node->right,result);
        result.push_back(node->key.ss);
        allHelper(node->left,result);
    }
    void kmaxHelper(Node* node, int&k, vector<string>&result){
        if(!node) return;
        kmaxHelper(node->right,k,result);
        if(k>0){
            result.push_back(node->key.ss);
            if(k){
                k--;
            }
        }
        kmaxHelper(node->left,k,result);
    }
    int sizeHelper(Node* node){
        if(node==nullptr){
            return 0;
        }
        return 1+sizeHelper(node->left)+sizeHelper(node->right);
    }
    AVLTree(){
        root=nullptr;
    }
    void insert(pair<int,string>key){
        root=insertHelper(root,key);
    }
    int size(){
        return sizeHelper(root);
    }
    vector<string> kmax(int k){
        vector<string>result;
        if(k==-1){
            allHelper(root,result);
        }
        else{
            kmaxHelper(root,k,result);
        }
        return result;
    }
};

string normalise(string s){
    string res=s;
    transform(res.begin(),res.end(),res.begin(),::tolower);
    return res;
}
struct User{
    string username,username_l;
    AVLTree posts;
    User(string uname){
        username=uname;
        username_l=normalise(uname);
    }
};
struct SocialNet{
    vector<User>users;
    map<string,int>vertex;
    vector<vector<int>>adj;
    map<pair<int,int>,bool>isadj;

    void adduser(string name){
        auto u=User(name);
        int id=users.size();
        users.push_back(u);
        vertex[u.username_l]=id;
        adj.push_back({});
    }
    void addfriend(string u1, string u2){
        string t1=normalise(u1);
        string t2=normalise(u2);
        int id1=vertex[t1];
        int id2=vertex[t2];
        if(isadj[make_pair(id1,id2)]){
            return;
        }
        isadj[make_pair(id1,id2)]=true;
        isadj[make_pair(id2,id1)]=true; 
        adj[id1].push_back(id2);
        adj[id2].push_back(id1);
    }
    void listfriends(string name){
        string t=normalise(name);
        int id=vertex[t];
        vector<pair<string,User*>>friends;
        for(auto v:adj[id]){
            friends.push_back({users[v].username_l,&users[v]});
        }
        sort(friends.begin(),friends.end());
        for(auto [f,u]:friends){
            cout << u->username << endl;
        }
    }
    void suggestfriends(string name, int n){
        string t=normalise(name);
        int id=vertex[t];
        map<int,int>mutual;
        for(auto u:adj[id]){
            for(auto v:adj[u]){
                if(!isadj[make_pair(id,v)]&&id!=v){
                    mutual[v]++;
                }
            }
        }
        vector<pair<int,string>>suggest;
        for(auto x:mutual){
            int ops=x.ss;
            string name=users[x.ff].username_l;
            suggest.push_back({ops,name});
        }
        sort(suggest.begin(),suggest.end(),[](const auto& a,const auto& b){
            if(a.first!=b.first){
                return a.first>b.first;
            }
            return a.second<b.second;
        });
        for(int i=0;i<min(n,(int)suggest.size());i++){
            cout << suggest[i].ss << " (" << suggest[i].ff << " mutual" << (suggest[i].ff>1?"s)":")") << endl;
        }
    }
    void degree(string u1, string u2){
        string t1=normalise(u1);
        string t2=normalise(u2);
        int id1=vertex[t1];
        int id2=vertex[t2];
        vector<int>dist(users.size(),-1);
        queue<int>q;
        q.push(id1);
        dist[id1]=0;
        while(!q.empty()){
            int u=q.front();q.pop();
            for(auto v:adj[u]){
                if(dist[v]==-1){
                    q.push(v);
                    dist[v]=dist[u]+1;
                }
            }
        }
        cout << "Seperated by "<< dist[id2] << " friendships" << endl;
    }
    void addpost(string name, string content){
        string t=normalise(name);
        int id=vertex[t];
        int sz=users[id].posts.size();
        users[id].posts.insert({sz,content});
    }
    void outputpost(string name, int n){
        string t=normalise(name);
        int id=vertex[t];
        vector<string>recent=users[id].posts.kmax(n);
        int j=1;
        cout << "Recent posts by: " << users[id].username << endl;
        cout << "-------------------------------" << endl;
        for(auto x:recent){
            cout << "POST #" << j << ": " << x.substr(2,x.size()-4) << endl;
            j++;
        }
        cout << "-------------------------------" << endl;
    }

};
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    SocialNet sn;
    string query;
    while(cin>>query){
        if(query=="ADD_USER"){
            string username;cin>>username;
            sn.adduser(username);
        }
        else if(query=="ADD_FRIEND"){
            string username1;cin>>username1;
            string username2;cin>>username2;
            sn.addfriend(username1,username2);
        }
        else if(query=="LIST_FRIENDS"){
            string username;cin>>username;
            sn.listfriends(username);
        }
        else if(query=="SUGGEST_FRIENDS"){
            string username;cin>>username;
            int N;cin>>N; 
            sn.suggestfriends(username,N);
        }
        else if(query=="DEGREES_OF_SEPARATION"){
            string username1;cin>>username1;
            string username2;cin>>username2;
            sn.degree(username1,username2);
        }
        else if(query=="ADD_POST"){
            string username;cin>>username;
            string post_content;
            getline(cin,post_content);
            sn.addpost(username,post_content);
        }
        else if(query=="OUTPUT_POSTS"){
            string username;cin>>username;
            int N;cin>>N;
            sn.outputpost(username,N);
        }
    }
    return 0;
}