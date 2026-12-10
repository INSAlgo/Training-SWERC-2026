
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

void do_test(){
    int n; cin >> n;
    int plu = 0, minu = 0;

    for (int i=0; i<n; i++){
        char temp; cin >> temp;
        if (temp == '+') plu++;
        else minu++;
    }

    tot = plu - minu;
    int q; cin >> q;

    for (int i=0; i<q; i++){
        int a, b; cin >> a  >> b;

        if (a > b){
            swap(a, b);
        }
        int mini = -minu;
        int maxi = plu+1;
        while(mini+1!=maxi){
            int mid = (mini+maxi)/2;
            if (geht(a, b, mid) < 0){
                maxi = mid;
            }else{
                mini = mid;
            }
        }
        if (geht(a, b, mini)==0){
            cout << "YES\n";
        }else {
            cout << "NO\n";
        }

    }

}






signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    do_test();

}
