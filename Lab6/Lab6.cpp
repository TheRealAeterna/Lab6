

#include <iostream>
#include <cstdlib>

using namespace std;

int input_non_negative(const char* prompt) {
    int value;

    do {
        cout << prompt;
        cin >> value;
        if (value < 0) {
            cout << "error > число отрицательное";
        }
    } while (value < 0);
    return value;
}

void expand_matrix(int*** matrix, int a, int b, int c, int d, int& rows, int& cols) {
    int _rows = rows + a;
    int _cols = cols + b;

    *matrix = (int**)realloc(*matrix, _rows * sizeof(int*));

    for (int i = 0; i < rows; i++) {
        (*matrix)[i] = (int*)realloc((*matrix)[i], _cols * sizeof(int));
    }

    for (int i = rows; i < _rows; i++) {
        (*matrix)[i] = (int*)malloc(_cols * sizeof(int));
    }

    for (int i = 0; i < _rows; i++) {
        for (int j = 0; j < _cols; j++) {
            if (i >= rows || j >= cols) {
                (*matrix)[i][j] = i * c + j * d;
            }
        }
    }

    rows = _rows;
    cols = _cols;
}

int* findZeroCols(int** matrix, int rows, int cols, int& zero_cnt) {
    int* tmp = (int*)malloc(cols * sizeof(int));
    zero_cnt = 0;

    for (int j = 0; j < cols; j++) {
        bool hasZero = false;

        for (int i = 0; i < rows; i++) {
            if (matrix[i][j] == 0) {
                hasZero = true;
                break;
            }
        }

        if (hasZero) {
            tmp[zero_cnt] = j;
            zero_cnt++;
        }
    }

    int* zero_cols = (int*)malloc(zero_cnt * sizeof(int));

    for (int i = 0; i < zero_cnt; i++) {
        zero_cols[i] = tmp[i];
    }

    free(tmp);
    return zero_cols;
}

void removeCols(int*** matrix, int rows, int& cols, int* removing_col, int remove_cnt) {
    if (remove_cnt == 0) { return; }

    int newcols = cols - remove_cnt;

    int** temp_matrix = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        temp_matrix[i] = (int*)malloc(newcols * sizeof(int));
        int newJ = 0;

        for (int j = 0; j < cols; j++) {
            bool sremove = false;
            for (int k = 0; k < remove_cnt; k++) {
                if (j == removing_col[k]) {
                    sremove = true;
                    break;
                }
            }

            if (!sremove) {
                temp_matrix[i][newJ] = (*matrix)[i][j];
                newJ++;
            }
        }
    }

    for (int i = 0; i < rows; i++) {
        free((*matrix)[i]);
    }
    free(*matrix);

    *matrix = temp_matrix;
    cols = newcols;
}

void LogMatrix(int** matrix, int rows, int cols) {
    cout << "matrix log" << endl;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << '\t';
        }
        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "rus");

    int** matrix = (int**)malloc(2 * sizeof(int*));
    for (int i = 0; i < 2; i++) {
        matrix[i] = (int*)malloc(2 * sizeof(int));
    }

    cout << "заполнение матрицы 2х2" << endl;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            cout << i << " " << j << " >> ";
            cin >> matrix[i][j];
        }
    }
    int rows = 2;
    int cols = 2;

    cout << "\nисходная матрица" << endl;
    LogMatrix(matrix, rows, cols);

    int a = input_non_negative("ввод А (количество строк снизу) >> ");
    int b = input_non_negative("ввод B (количество столбцов справа) >> ");

    int c, d;
    cout << "ввод С >> ";
    cin >> c;
    cout << "ввод D >> ";
    cin >> d;

    expand_matrix(&matrix, a, b, c, d, rows, cols);

    cout << "итоговая матрица:" << endl;
    LogMatrix(matrix, rows, cols);

    int zero_cnt;
    int* zero_cols = findZeroCols(matrix, rows, cols, zero_cnt);

    cout << "столбцы с нулевыми значениями: ";

    if (zero_cnt == 0) {
        cout << "нет" << endl;
    }
    else {
        for (int i = 0; i < zero_cnt; i++) {
            cout << zero_cols[i] << " ";
        }
        cout << endl;
    }

    removeCols(&matrix, rows, cols, zero_cols, zero_cnt);

    cout << "итоговый вид матрицы после удаление столбцов с нулями" << endl;
    LogMatrix(matrix, rows, cols);

    free(zero_cols);
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);

    // пункт 2

    double a, b;

    cout << "ввод чисел для пункта 2" << endl
        << "a >> ";
    cin >> a;
    cout << "b >> ";
    cin >> b;

    double* ptr_a = new double;
    double* ptr_b = new double;

    *ptr_a = a;
    *ptr_b = b;

    *ptr_a *= 3;
    a = *ptr_a;

    cout << "изменения а после действий с указателем ptr_a >> " << a << endl;

    double tmp = *ptr_a;

    *ptr_a = *ptr_b;
    *ptr_b = tmp;

    a = *ptr_a;
    b = *ptr_b;

    cout << "значения a и b после изменения значений указателей местами:\na = " << a << endl
        << "b = " << b << endl;

    delete ptr_a;
    delete ptr_b;

    return 0;
}