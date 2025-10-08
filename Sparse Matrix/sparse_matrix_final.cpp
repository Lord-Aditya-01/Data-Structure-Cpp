#include <iostream>
using namespace std;

class Sparse {
public:
    int r, c, v;

    void transpose_matrix(Sparse s1[], int size);
    void fast_transpose(Sparse s1[], Sparse s2[], int size);
    void add_matrix(Sparse s1[], Sparse s2[], Sparse result[]);
    void mul_matrix(Sparse s1[], Sparse s2[], Sparse resultmul[]);
};
// ----------------- Transpose -----------------
void Sparse::transpose_matrix(Sparse s1[], int size) {
    for (int i = 0; i <= size; i++) {
        int temp = s1[i].r;
        s1[i].r = s1[i].c;
        s1[i].c = temp;
    }

    for (int j = 1; j <= size - 1; j++) {
        for (int i = 1; i <= size - j; i++) {
            if ((s1[i].r > s1[i + 1].r) ||
                (s1[i].r == s1[i + 1].r && s1[i].c > s1[i + 1].c)) {

                int temp = s1[i].r;
				s1[i].r = s1[i + 1].r;
				s1[i + 1].r = temp;

				int temp1 = s1[i].c;
				s1[i].c = s1[i + 1].c;
				s1[i + 1].c = temp1;

				int temp2 = s1[i].v;
				s1[i].v = s1[i + 1].v;
				s1[i + 1].v = temp2;
            }
        }
    }

    cout << "Transpose of matrix:\n";
    for (int i = 0; i <= size; i++) {
        cout << s1[i].r << " " << s1[i].c << " " << s1[i].v << endl;
    }
}

// ----------------- Fast Transpose -----------------
void Sparse::fast_transpose(Sparse s1[], Sparse s2[], int size) {
    int total_array[50], index_array[50];  

    int rows = s1[0].r;
    int cols = s1[0].c;
    int terms = s1[0].v;

    s2[0].r = cols;   
    s2[0].c = rows;   
    s2[0].v = terms;  

    if (terms > 0) {
        for (int i = 0; i < cols; i++) {
        	total_array[i] = 0;
		}
            
        for (int i = 1; i <= terms; i++) {
            total_array[s1[i].c]++;        	
		}

        index_array[0] = 1;
        for (int i = 1; i < cols; i++) {
        	index_array[i] = index_array[i - 1] + total_array[i - 1];
		}
            
        for (int i = 1; i <= terms; i++) {
            int col = s1[i].c;
            int pos = index_array[col];

            s2[pos].r = s1[i].c;
            s2[pos].c = s1[i].r;
            s2[pos].v = s1[i].v;

            index_array[col]++;
        }
    }
}

// ----------------- Addition -----------------
void Sparse::add_matrix(Sparse s1[], Sparse s2[], Sparse result[]) {
    if (s1[0].r != s2[0].r || s1[0].c != s2[0].c) {
        cout << "Matrix dimensions do not match for addition.\n";
        result[0].v = 0;
        return;
    }

    result[0].r = s1[0].r;
    result[0].c = s1[0].c;

    int i = 1, j = 1, k = 1;
    while (i <= s1[0].v && j <= s2[0].v) {
        if (s1[i].r < s2[j].r || (s1[i].r == s2[j].r && s1[i].c < s2[j].c)) {
            result[k++] = s1[i++];
        }
        else if (s2[j].r < s1[i].r || (s2[j].r == s1[i].r && s2[j].c < s1[i].c)) {
            result[k++] = s2[j++];
        }
        else { 
            result[k].r = s1[i].r;
            result[k].c = s1[i].c;
            result[k].v = s1[i].v + s2[j].v;
            if (result[k].v != 0) k++;  
            i++; j++;
        }
    }

    while (i <= s1[0].v) result[k++] = s1[i++];
    while (j <= s2[0].v) result[k++] = s2[j++];

    result[0].v = k - 1;

    cout << "\nResultant Matrix after Addition:\n";
    for (int x = 0; x <= result[0].v; x++) {
        cout << result[x].r << " " << result[x].c << " " << result[x].v << endl;
    }
}

// ----------------- Multiplication -----------------
void Sparse::mul_matrix(Sparse s1[], Sparse s2[], Sparse resultmul[]) {
    if (s1[0].c != s2[0].r) {
        cout << "Multiplication not possible!\n";
        return;
    }

    Sparse s2T[50];
    fast_transpose(s2, s2T, s2[0].v);

    int resCount = 0;

    int rowStart = 1;
    while (rowStart <= s1[0].v) {
        int row = s1[rowStart].r;

        int rowEnd = rowStart;
        while (rowEnd <= s1[0].v && s1[rowEnd].r == row) rowEnd++;

        int colStart = 1;
        while (colStart <= s2T[0].v) {
            int col = s2T[colStart].r;

            int colEnd = colStart;
            while (colEnd <= s2T[0].v && s2T[colEnd].r == col) colEnd++;

            int sum = 0;
            for (int i = rowStart; i < rowEnd; i++) {
                for (int j = colStart; j < colEnd; j++) {
                    if (s1[i].c == s2T[j].c) {
                        sum += s1[i].v * s2T[j].v;
                    }
                }
            }

            if (sum != 0) {
                resCount++;
                resultmul[resCount].r = row;
                resultmul[resCount].c = col;
                resultmul[resCount].v = sum;
            }

            colStart = colEnd;
        }

        rowStart = rowEnd;
    }

    resultmul[0].r = s1[0].r;
    resultmul[0].c = s2[0].c;
    resultmul[0].v = resCount;

    cout << "\nMultiplication Result (R C V):\n";
    for (int i = 0; i <= resultmul[0].v; i++) {
        cout << resultmul[i].r << " " << resultmul[i].c << " " << resultmul[i].v << endl;
    }
}


int main() {
    Sparse s1[10], s2[10], result[20], resultmul[20];

    int m, n;
    cout << "Enter number of rows and columns: ";
    cin >> m >> n;

    int matrix[m][n];
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
        	cout << "Enter matrix element at: " << i << "," << j << " : " ;
            cin >> matrix[i][j];
        }
    }

    cout << "\nInput Matrix:\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << "\n";
    }

    int count = 0, k = 1;

    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] != 0) {
                s1[k].r = i;
                s1[k].c = j;
                s1[k].v = matrix[i][j];
                k++; count++;
            }
        }
    }
    s1[0].r = m;
    s1[0].c = n;
    s1[0].v = count;
    


    while (true) {
        int choice;
        cout << "\n1. Display Sparse Matrix\n2. Transpose\n3. Fast Transpose\n4. Addition\n5. Multiplication\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "\nSparse Matrix:\nR C V\n";
                for (int i = 0; i <= s1[0].v; i++) {
                    cout << s1[i].r << " " << s1[i].c << " " << s1[i].v << endl;
                }
                break;

            case 2:
                s1[0].transpose_matrix(s1, s1[0].v);
                break;
                
			case 3:
				s1[0].transpose_matrix(s1, s1[0].v);
//				s1[0].fast_transpose(s1, s2, s1[0].v);
				break;
				
            case 4:
                cout << "Enter Second Sparse Matrix (R C V form):\n";
                cout << "Rows: "; cin >> s2[0].r;
                cout << "Cols: "; cin >> s2[0].c;
                cout << "Non-zero count: "; cin >> s2[0].v;
                for (int i = 1; i <= s2[0].v; i++) {
                    cout << "Row: "; cin >> s2[i].r;
                    cout << "Col: "; cin >> s2[i].c;
                    cout << "Val: "; cin >> s2[i].v;
                }
                s1[0].add_matrix(s1, s2, result);
                break;

            case 5:
                cout << "Enter Second Sparse Matrix (R C V form):\n";
                cout << "Rows: "; cin >> s2[0].r;
                cout << "Cols: "; cin >> s2[0].c;
                cout << "Non-zero count: "; cin >> s2[0].v;
                for (int i = 1; i <= s2[0].v; i++) {
                    cout << "Row: "; cin >> s2[i].r;
                    cout << "Col: "; cin >> s2[i].c;
                    cout << "Val: "; cin >> s2[i].v;
                }
                s1[0].mul_matrix(s1, s2, resultmul);
                break;

            case 6:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
        }
    }
    return 0;
}
