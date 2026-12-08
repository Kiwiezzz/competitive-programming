// Problem: L-Tromino Tiling on a 2^k x 2^k board with one missing cell
// Approach: Recursive divide and conquer placing a central L-tromino to reduce into four subboards
// Complexity: Time O(n^2) | Space O(n^2)

#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;
int t = 0;

void ShowBoard(const vector<vector<int>>& board){

    for(const auto& columns : board){
        for(const auto& rows : columns){
            cout << rows << " ";
        }
        cout << endl;
    }
}

void ShowBoardEstetico(const vector<vector<int>>& board) {
    int n = board.size();
    
    // Ancho dinámico por columna según el valor máximo esperado
    // Para n=8 hay max 21 trominos, así que 3 espacios por columna basta.
    int cellWidth = 3; 

    // Línea divisoria superior/intermedia
    auto printLine = [&]() {
        cout << "  +";
        for (int i = 0; i < n; ++i) {
            cout << string(cellWidth + 2, '-');
            if (i < n - 1) cout << "+";
        }
        cout << "+\n";
    };

    cout << "\n";
    printLine();

    for (int r = 0; r < n; ++r) {
        cout << "  |";
        for (int c = 0; c < n; ++c) {
            int val = board[r][c];

            // Si es la casilla vacía (-1), mostramos un símbolo destacado
            if (val == -1) {
                // "\033[1;31m X \033[0m" imprime 'X' en rojo brillante si tu terminal soporta ANSI
                cout << " " << setw(cellWidth) << "X" << " ";
            } else {
                cout << " " << setw(cellWidth) << val << " ";
            }

            cout << "|";
        }
        cout << "\n";
        printLine();
    }
    cout << "\n";
}

void place_tile(int x1, int y1, int x2, int y2, int x3, int y3,
     vector<vector<int>> &grid){
         
    t++;
    grid[x1][y1] = t;
    grid[x2][y2] = t;
    grid[x3][y3] = t;
}

void solve(int size, vector<vector<int>>& grid, int x, int y, int xdel, int ydel){
    
    // IF de parada
    if (size == 1){
        return;
    }

    int mid = size / 2;

    // Primer cuadrante (Superior Izquierdo)
    if(xdel < x + mid && ydel < y + mid){

        place_tile(x + mid, y + mid - 1, 
                   x + mid - 1, y + mid, 
                   x + mid, y + mid, grid);

        // Division de malla
        solve(mid, grid, x, y, xdel, ydel);
        solve(mid, grid, x + mid, y, x + mid, y + mid - 1);
        solve(mid, grid, x, y + mid, x + mid - 1, y + mid);
        solve(mid, grid, x + mid, y + mid, x + mid, y + mid);
    }
    // Segundo cuadrante (Inferior Izquierdo)
    else if(xdel >= x + mid && ydel < y + mid){

        place_tile(x + mid - 1, y + mid - 1, 
                   x + mid - 1, y + mid, 
                   x + mid, y + mid, grid);

        // Division de malla
        solve(mid, grid, x, y, x + mid - 1, y + mid - 1);
        solve(mid, grid, x + mid, y, xdel, ydel);
        solve(mid, grid, x, y + mid, x + mid - 1, y + mid);
        solve(mid, grid, x + mid, y + mid, x + mid, y + mid);
    }
    // Tercer cuadrante (Superior Derecho)
    else if(xdel < x + mid && ydel >= y + mid){
           
        place_tile(x + mid - 1, y + mid - 1, 
                   x + mid, y + mid - 1, 
                   x + mid, y + mid, grid);

        // Division de malla
        solve(mid, grid, x, y, x + mid - 1, y + mid - 1);
        solve(mid, grid, x + mid, y, x + mid, y + mid - 1);
        solve(mid, grid, x, y + mid, xdel, ydel);
        solve(mid, grid, x + mid, y + mid, x + mid, y + mid);
    }
    // Cuarto cuadrante (Inferior Derecho)
    else {
    
        place_tile(x + mid - 1, y + mid - 1, 
                   x + mid, y + mid - 1, 
                   x + mid - 1, y + mid, grid);

        // Division de malla
        solve(mid, grid, x, y, x + mid - 1, y + mid - 1);
        solve(mid, grid, x + mid, y, x + mid, y + mid - 1);
        solve(mid, grid, x, y + mid, x + mid - 1, y + mid);
        solve(mid, grid, x + mid, y + mid, xdel, ydel);
    }
}
int main(){

    int n;
    cin >> n;

    vector<vector<int>> board(n, vector<int>(n, 0));

    int col, row;
    cin >> col >> row;

    board[row][col] = -1;

    solve(n,board,0,0,row,col);
    ShowBoardEstetico(board);

    return 0;
}
