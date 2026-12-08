// Problem: https://cses.fi/problemset/task/1716
// Approach: Stars and bars C(n + m - 1, m) mod 10^9 + 7 via binary exponentiation (Fermat's little theorem)
// Complexity: Time O(n + m) | Space O(1)

#include <iostream>
#include <cmath>
 
using namespace std;
 
typedef long long ll;
const ll MOD = 1e9 + 7;
 
ll factorial(ll n) {
    ll result = 1;
    for (ll i = 1; i <= n; ++i) {
        result = (result * i) % MOD;
    }
    return result;
}
 
//Función para elevar a potencia rápida (Exponenciación Binaria)
//Para exponentes grandes se basa en la propiedad de que:
//Si el exponente es para par, entonces a^b = (a^(b/2))^2
//Si el exponente es impar, entonces a^b = a * a^(b-1)
ll power(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}
 
// Inverso modular usando el Pequeño Teorema de Fermat
ll modInverse(ll n) {
    return power(n, MOD - 2);
}
 
int main() {
    int n,m;
    std::cin >> n >> m;
 
    ll num = factorial(m + n - 1);
    ll den = (factorial(m) * factorial(n - 1)) % MOD; 
 
    //El problema nos exige usar respuestas en forma de residuos de MOD para evitar overflow 
    //El teorema de Fermat se usa en este caso que la division sea como multiplicar por un entero
    //(inverso modular), es decir, a/b mod M = a * b^(-1) mod M
    ll combination = (num * modInverse(den)) % MOD;
 
    std::cout << combination << std::endl;
    return 0;
 
}