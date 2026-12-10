
#include <bits/stdc++.h>
#define int long long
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

int tot = 0;

int geht(int a, int b, int k){
    return a*k + b * (tot - k);
}

bool frac_sort(vc<int> a, vc <int> b){
    return (a[0]*b[1] < b[0]*a[1]);
}
bool frac_sort2(vc<int> a, vc <int> b){
    return a[0] < b[0];
}
void do_test(){
    int n; cin >> n;
    int plu = 0, minu = 0;

    for (int i=0; i<n; i++){
        char temp; cin >> temp;
        if (temp == '+') plu++;
        else minu++;
    }

    tot = plu - minu;
    if (tot <0){
        tot*=-1;
        swap(minu, plu);
    }
    int q; cin >> q;

    vc <vc <int> > qer (q, vc <int> (3));
    vc <bool > sol (q+1, false);
    vc <bool> sol2 (q, false);
    for (int i=0; i<q; i++){
        int a, b; cin >> a >> b;
        if (b<0){
            a*=-1; b*=-1;
        }
        if (a > b){
            swap(a, b);
        }
        qer[i] = {a, b, i};

        if (a == 0 || b == 0){
            sol[i] = true;
            qer[i] = {1, 1, q};
        }
        int x = -1;
        if (b!=a) x = b*tot/(b-a);
        if (tot == 0 || a*b == 0){
            sol2[i] = true;
        }
        else if (b == a){
            sol2[i] = false;
        }
        else if (b*tot%(b-a) !=0){
            sol2[i] = false;
        }
        else if (x<-minu || x > plu){
            sol2[i] = false;
        }
        else{
            sol2[i] = true;
        }
    }
    sort(qer.begin(), qer.end(), frac_sort);
    int k = 0;
    for (auto next : qer){
      //  print(next);
     //   p(k); p (geht(next[0], next[1], k));
        while(k<=plu){
       //     p(k); p (geht(next[0], next[1], k));
            if (geht(next[0], next[1], k) == 0){
                sol[next[2]] = true;
                break;
            }
            if (geht(next[0], next[1], k) > 0) k++;
            else break;
        }
    }
    for (int i=0; i<q; i++){
        if (sol[i]!=sol2[i]){
            cout << i << " ";
            cout << "PROBLEM!!" << endl;
        }
        if (sol[i]){
            cout << "YES\n";
        }else{
            cout << "NO\n";
        }
    }

}




signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    do_test();
}
