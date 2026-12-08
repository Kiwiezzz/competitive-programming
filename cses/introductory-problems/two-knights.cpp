// Problem: https://cses.fi/problemset/task/1072
// Approach: Combinatorial counting subtracting 2x3 and 3x2 attacking regions
// Complexity: Time O(k) total (O(1) per board size) | Space O(1)

//El tablero tiene k^2 cuadrados, al colocar un caballo
//se elimina una casilla disponible donde colocar el otro
//por lo tanto, existen un total de k combinado 2 formas
//de colocar los caballos: k^2(k-1)/2
// 
//Ahora el problema se reduce en restar aquellas posiciones
//donde los caballos si atacan entre si, estos se pueden atacar
//en un rectangulo de 2x3 o 3x2 cuadrados y se pueden atacar 
//un total de 2 formas por rectangulo.
//
//Cuantos rectangulos de 2x3 o 3x2 se pueden formar en un tablero de k x k?
//como el tablero es identico en ambos casos el analisis es el mismo si 
//nos enfocamos en una de las formas.
//Un rectangulo 2x3 tiene 3 columnas, si nos paramos en la primera columna y 
//primera fila de ese rectangulo se puede poner en cada cuadro a lo largo del 
//tablero un total de k - 2 veces, ya que se lo contrario, este se saldria del
//tablero y no tendria sentido. Lo mismo sucede con las filas, se puede colocar
//un total de k - 1 veces, por lo tanto, el numero de combinaciones de posibles
//posiciones de un rectangulo 2x3 es (k - 2)(k - 1). Ahora bien, como se menciono
//antes, esto sucede tambien para los rectangulos 3x2, por lo que ahora tenemos
//2(k - 2)(k - 1) posiciones donde los caballos se atacan entre si.
//Finalmente, el numero de veces que se actacan los caballos en uno de estos
//rectangulos es de 2 por lo que el numero de veces que se atacan los caballos es 
//de 4(k - 2)(k - 1). Esto se lo restamos a la cantidad total de formas de colocar
//los caballos.
 
#include <iostream>
 
using namespace std;
 
typedef long long ll;
const ll MOD = 1e9 + 7;
 
void solve(int k) {
    ll total_positions = (ll)k * k * (k * k - 1) / 2;
    ll attack_squares = 4LL * (k - 1) * (k - 2);
 
    ll result = total_positions - attack_squares;
    cout << result << endl;
}
 
int main() {
    int k;
    cin >> k;
 
    for(int i = 1; i<=k; i++){
        solve(i);
    }
 
    return 0;
}