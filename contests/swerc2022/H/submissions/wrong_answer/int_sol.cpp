
#include <bits/stdc++.h>
//#define int long long
#define ld long double
#define vc vector
#define s second
#define f first

#define p(v) cout << #v << ": " << v << endl;
#define print(v) cout << #v << ": "; for (auto x : v )cout << x << " "; cout << endl;


//#include 'prettyprint.hpp'

using namespace std;


typedef pair <int, int> pii;


int xmax(int & a, int b){
    return a = max(a, b);
}
int xmin(int & a, int b){
    return a = min(a, b);
}



void do_test(){
    int n; cin >> n;
    int plu = 0, minu = 0;

    for (int i=0; i<n; i++){
        char temp; cin >> temp;
        if (temp == '+') plu++;
        else minu++;
    }
    int tot = plu - minu;
    int q;
  //  cerr << tot << endl;
    cin >> q;
    for (int i=0; i<q; i++){
        int a, b; cin >> a  >> b;

        if (tot == 0 || a*b == 0){
            cout << "YES\n";
            continue;
        }
        if (b == a){
            cout << "NO\n";
            continue;
        }
        if (b*tot%(b-a) !=0){
            cout << "NO\n";
            continue;
        }

        int x = b*tot/(b-a);
       // cerr << x << endl;
        if (x<-minu || x > plu){
         //   cerr << "here" << endl;
            cout << "NO\n"; continue;

        }
        cout << "YES\n";
    }
}


signed main(){

    ios_base::sync_with_stdio(false);
    cin.tie(0);
    do_test();
}
