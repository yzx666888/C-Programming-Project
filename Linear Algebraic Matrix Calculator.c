#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "Linear Algebraic Matrix Calculator.h"

/*
與矩陣運算相關函數
第一部分：矩陣工具函數 (內存管理與 I/O)
這部分負責矩陣的創建、銷毀，以及與用戶的交互

1. create_matrix
·功能：動態分配內存以創建一個指定大小的矩陣
·參數：
    int rows：矩陣的行數
    int cols：矩陣的列數

·內部變數：
    Matrix* m：指向矩陣結構體的指針
    i：循環計數變數

·運行機制：
    先分配 Matrix 結構體本身的內存
    分配 m->data（指向行指針數組的指針）的內存
    使用 for 循環，為每一行分配具體的 double 數組內存
    如果在分配過程中失敗（malloc 返回 NULL），會觸發錯誤處理，釋放已分配的內存並返回 NULL
·實現目的：C 語言沒有內建的高級矩陣類型，必須手動管理二維數組的內存

2. free_matrix
·功能：釋放矩陣佔用的所有內存，防止內存洩漏

·參數：
    Matrix* m：要釋放的矩陣指針

·運行機制：
    遍歷每一行，釋放 m->data[i]（具體數值陣列）
    釋放 m->data（行指針數組）
    釋放 m（結構體本身）
    實現目的：對應 create_matrix，確保程式長時間運行時不會耗盡內存

3. input_matrix
·功能：引導用戶輸入矩陣元素，並處理輸入錯誤

·參數：
    Matrix* m：要寫入數據的矩陣對象
    const char* name：矩陣的名字（如 "A" 或 "B"），用於顯示提示信息。

·運行機制：
    打印範例：先生成一個數字網格（Example），告訴用戶輸入的順序（從左到右，從上到下）。
    循環讀取：使用雙重循環遍歷矩陣的每個位置。
    輸入驗證：使用 scanf 的返回值判斷用戶是否輸入了數字，如果輸入了非數字字符，會清空輸入緩衝區（while...getchar）並讓用戶重新輸入當前數值。

4. print_matrix
·功能：格式化輸出矩陣內容。

·參數：
    const Matrix* m：要打印的矩陣（const 只讀，不修改）
    const char* name：矩陣名字

·運行機制：
    雙重循環遍歷矩陣數據
    數值修正：如果數值極小（fabs(val) < 1e-9），強制設為 0.0，避免打印出 -0.000 這種讓人困惑的結果
    使用 %8.3lf 格式控制符，保持列對齊和保留三位小數

5. copy_matrix
·功能：深拷貝（Deep Copy）一個矩陣
·參數：const Matrix* src（源矩陣）
·運行機制：創建一個新矩陣 dest，然後將 src 的每個元素值複製過去
·實現目的：在高斯消元或求秩運算時，需要修改矩陣內容。為了不破壞原始數據，必須先複製一份副本進行運算


第二部分：矩陣核心運算算法,線性代數的數學實現

6. calculate_recursive_determinant (輔助函數)
•	功能：遞歸計算方陣的行列式
•	參數：m (矩陣), size (當前遞歸的矩陣大小)
•	運行機制：
    基底條件 (Base Case)：如果是 1x1 矩陣，返回該元素；如果是 2x2，返回 ad-bc
    遞歸步驟：使用拉普拉斯展開 (Laplace Expansion) 沿第一行展開
        1.	對於第一行的每個元素，創建對應的“餘子式矩陣”，用於去除當前行和列
        2.	遞歸調用自身計算餘子式的行列式
        3.	根據位置符號（正/負）累加結果

7. determinant (包裝函數)
•	功能：計算行列式的公開接口
•	機制：檢查矩陣是否為方陣（行=列），如果是則調用上面的遞歸函數，否則報錯

8. add_matrices / subtract_matrices / multiply_matrices
•	功能：矩陣加法、減法、乘法
•	參數：矩陣 A 和 B
•	機制：
    加/減：檢查維度是否相同，然後對應元素相加減
    乘法：檢查 A 的列數是否等於 B 的行數，使用三重循環（i, j, k）計算點積

9. transpose_matrix
•	功能：矩陣轉置
•	機制：創建一個行與列互換的新矩陣，並對內部元素賦值

10. inverse_matrix
•	功能：計算逆矩陣
•	機制：使用 高斯-約旦消元法 (Gauss-Jordan Elimination)
        1.	前置檢查：必須是方陣且行列式不為 0
        2.	構造增廣矩陣：建立一個新的大矩陣，左邊是原矩陣，右邊是單位矩陣
        3.	消元過程：
            選主元 (Pivoting)：選擇當前列絕對值最大的行交換到當前行，增加數值穩定性
            歸一化：將主元行除以主元值，使主對角線元素變為 1
        	消去：將其他行的對應列元素消為 0
        4.	提取結果：運算結束後，左邊變成了單位矩陣，右邊就是原矩陣對應的逆矩陣

11. rank_matrix
•	功能：計算矩陣的秩 (Rank)
•	機制：使用 高斯消元法 化為行階梯形矩陣 (Row Echelon Form)
        1.	複製矩陣，不破壞原數據
        2.	進行行變換消元
        3.	統計非全零行的數量，即為秩



第三部分：主選單與遊戲邏輯
12. matrix_calculator
•	功能：控制計算器的主要執行邏輯和選單流程
•	參數：
        u_current：當前用戶結構體指針（用於顯示名字和分數）
        u_list_ptr / user_count_ptr：雖然傳入了用戶列表指針，但在這個函數內部暫時主要只用到 u_current，保留這些參數是為了未來可能的擴展性
•	變數：
        choice ：用戶選擇時輸入的選項
        A, B, R ：三個矩陣指針，分別存儲輸入和結果
•	運行機制：
        使用 while(1) 死循環維持選單顯示
        根據用戶輸入的 choice，先判斷是需要輸入一個矩陣還是兩個矩陣，並調用 create_matrix 和 input_matrix
        使用 switch 語句調用對應的數學函數（如 inverse_matrix(A)）
        每次運算結束後，調用 free_matrix 釋放 A、B、R 的內存，防止在 while 循環中重複分配導致內存洩漏

13. matrix_practice_game
•	功能：2x2 行列式練習小遊戲
•	參數：user* u_current（用於更新用戶分數）
•	變數：a, b, c, d ：矩陣元素
                correct_answer：函數計算出的正確結果
                user_answer：用戶計算出的結果
•	運行機制：
        1.	srand(time(NULL))：初始化隨機數種子
        2.	rand() % 21 - 10：生成 -10 到 10 之間的隨機整數填充矩陣
        3.	計算正確答案 ad - bc
        4.	接收用戶輸入並比對
        5.	獎懲機制：答對 score += 10，答錯 score -= 5（最低扣到 0 分）
*/

// 创建一个指定大小的矩阵
Matrix* create_matrix(int rows, int cols) {
    // 1. 分配矩陣結構體本身的內存 (存儲 rows, cols 和 data 指針)
    Matrix* m = (Matrix*)malloc(sizeof(Matrix));
    if (m == NULL) return NULL; // 如果內存分配失敗，返回 NULL
    m->rows = rows; //設置行數
    m->cols = cols; //設置列數
    // 2. 分配一個指針數組，用來存放每一行的首地址 (相當於二維數組的行索引)
    m->data = (double**)malloc(rows * sizeof(double*));
    if (m->data == NULL) { // 如果分配失敗
        free(m); // 釋放剛才分配的結構體
        return NULL;
    }
    // 3. 循環為每一行分配具體的 double 數組 (存放實際數值)
    for (int i = 0; i < rows; i++) {
        m->data[i] = (double*)malloc(cols * sizeof(double));
        if (m->data[i] == NULL) {// 如果某一行分配失敗
            // 必須把之前已經分配成功的行都釋放掉，防止內存洩漏
            for (int j = 0; j < i; j++) free(m->data[j]);
            free(m->data);// 釋放行指針數組
            free(m);// 釋放結構體
            return NULL;
        }
    }
    return m;// 返回創建好的矩陣指針
}

// 释放矩阵内存
void free_matrix(Matrix* m) {
    if (m == NULL) return;// 如果矩陣本來就是空的，直接返回

    // 1. 先釋放每一行的具體數據 (裡層)
    for (int i = 0; i < m->rows; i++) {
        free(m->data[i]);
    }

    // 2. 釋放行指針數組 (中間層)
    free(m->data);

    // 3. 釋放結構體本身 (外層)
    free(m);
}

// 输入矩阵元素 (Update: More human-friendly input format)
void input_matrix(Matrix* m, const char* name) {
    // 提示用戶輸入格式
    printf("\nPlease input Matrix %s (%dx%d) in the following format:\n", name, m->rows, m->cols);
    printf("Separate each number with a space, and press Enter after each row.\n");

    // 打印範例矩陣
    printf("Example:\n");

    for (int i = 0; i < m->rows; i++) {
        // 打印 1, 2, 3... 告訴用戶順序是從左到右，從上到下
        for (int j = 0; j < m->cols; j++) {
            printf("%d ", (i * m->cols) + j + 1);
        }
        printf("\n");
    }
    printf("------------------------------------------------\n");
    printf("Enter your values below:\n");
    //讓用戶輸入數據的for循環
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            // scanf 讀取一個 double。如果返回值不為 1，說明輸入錯誤（比如輸入了字母）
            if (scanf("%lf", &m->data[i][j]) != 1) {
                printf("Invalid input detected. Please ensure you enter numbers.\n");
                // 清空緩衝區
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                j--;// 讓 j 減 1，目的是讓用戶重新輸入當前這一個數值
            }
        }
    }
    printf("Matrix %s input complete.\n", name);
}

// 打印矩阵
void print_matrix(const Matrix* m, const char* name) {
    if (m == NULL) {// 空指針檢查
        printf("Matrix %s is NULL.\n", name);
        return;
    }
    printf("\nMatrix %s (%dx%d):\n", name, m->rows, m->cols);
    for (int i = 0; i < m->rows; i++) {
        printf("| ");// 每一行的左邊界
        for (int j = 0; j < m->cols; j++) {
            // 如果數值非常接近0（例如 1e-15），則顯示為 0.000 以免出現 -0.000
            double val = m->data[i][j];
            if (fabs(val) < 1e-9) val = 0.0;
            printf("%8.3lf ", val);// 佔寬8位，保留3位小數
        }
        printf("|\n");// 打印每一行的右邊界並換行
    }
}

// 複製矩陣（用於高斯消元時不破壞原矩陣）
Matrix* copy_matrix(const Matrix* src) {
    if (src == NULL) return NULL;
    // 創建一個和源矩陣一樣大的新矩陣
    Matrix* dest = create_matrix(src->rows, src->cols);
    if (dest == NULL) return NULL;
    // 雙重循環將數據從 src 複製到 dest
    for (int i = 0; i < src->rows; i++) {
        for (int j = 0; j < src->cols; j++) {
            dest->data[i][j] = src->data[i][j];
        }
    }
    return dest;// 返回創建的副本矩陣
}

//  矩陣運算核心函數
// 使用遞歸法求行列式的數值
double calculate_recursive_determinant(const Matrix* m, int size) {
    // 基底情況 1：1x1 矩陣，行列式就是元素本身
    if (size == 1) {
        return m->data[0][0];
    }
    // 基底情況 2：2x2 矩陣，公式 ad - bc
    if (size == 2) {
        return m->data[0][0] * m->data[1][1] - m->data[0][1] * m->data[1][0];
    }

    double det = 0;
    int sign = 1; // 符號位，初始為正 (+1, -1, +1...)

    // 拉普拉斯展開：沿著第一行展開
    for (int j = 0; j < size; j++) {
        // 創建一個 (size-1) x (size-1) 的子矩陣
        Matrix* submatrix = create_matrix(size - 1, size - 1);
        // 填充子矩陣：劃掉第 0 行和第 j 列
        int sub_i = 0;
        // 從第 1 行開始遍歷原矩陣
        for (int i = 1; i < size; i++) {
            int sub_j = 0;
            for (int k = 0; k < size; k++) {// 遍歷列
                if (k == j) continue;// 跳過當前展開列 j
                submatrix->data[sub_i][sub_j] = m->data[i][k];
                sub_j++;
            }
            sub_i++;
        }
        // 遞歸公式：det += 符號 * 當前元素 * 子矩陣行列式
        det += sign * m->data[0][j] * calculate_recursive_determinant(submatrix, size - 1);
        sign = -sign;// 變換符號
        free_matrix(submatrix);//釋放子矩陣內存
    }

    return det;
}

double determinant(const Matrix* m) { //檢查是否為方陣

    if (m->rows != m->cols) {
        printf("Error: Determinant can only be calculated for a square matrix.\n");
        return NAN;
    }
    return calculate_recursive_determinant(m, m->rows);
}

Matrix* add_matrices(const Matrix* A, const Matrix* B) { //矩陣加法
	if (A->rows != B->rows || A->cols != B->cols) { //檢查做加法的兩矩陣是否維度相同
        printf("Error: Matrices must have the same dimensions for addition.\n");
        return NULL;
    }
	Matrix* C = create_matrix(A->rows, A->cols); //創建結果矩陣
    if (C == NULL) return NULL;

	for (int i = 0; i < A->rows; i++) { //雙重循環進行矩陣加法
		for (int j = 0; j < A->cols; j++) {//對應元素相加
			C->data[i][j] = A->data[i][j] + B->data[i][j];//將結果存入新矩陣
        }
    }
    return C;
}

Matrix* subtract_matrices(const Matrix* A, const Matrix* B) { //矩陣減法
	if (A->rows != B->rows || A->cols != B->cols) {//檢查做減法的兩矩陣是否維度相同
        printf("Error: Matrices must have the same dimensions for subtraction.\n");
        return NULL;
    }
	Matrix* C = create_matrix(A->rows, A->cols);//創建結果矩陣
    if (C == NULL) return NULL;

	for (int i = 0; i < A->rows; i++) {//雙重循環進行矩陣減法
		for (int j = 0; j < A->cols; j++) {//對應元素相減
			C->data[i][j] = A->data[i][j] - B->data[i][j];//將結果存入新矩陣
        }
    }
    return C;
}

Matrix* multiply_matrices(const Matrix* A, const Matrix* B) { //矩陣乘法
	if (A->cols != B->rows) {//檢查矩陣乘法的維度條件
        printf("Error: Number of columns in A must equal number of rows in B for multiplication.\n");
        return NULL;
    }
	Matrix* C = create_matrix(A->rows, B->cols);//創建結果矩陣
    if (C == NULL) return NULL;

	for (int i = 0; i < A->rows; i++) {//三重循環計算矩陣乘法
		for (int j = 0; j < B->cols; j++) {//計算 C 的每個元素
			double sum = 0;//初始化累加和
			for (int k = 0; k < A->cols; k++) {//內層循環計算點積
				sum += A->data[i][k] * B->data[k][j];//累加乘積
            }
			C->data[i][j] = sum;//將結果存入新矩陣
        }
    }
    return C;
}

Matrix* transpose_matrix(const Matrix* m) {//矩陣轉置
	Matrix* T = create_matrix(m->cols, m->rows);//創建新矩陣用於存儲轉置後的矩陣
    if (T == NULL) return NULL;

	for (int i = 0; i < m->rows; i++) { //雙重循環進行轉置操作
		for (int j = 0; j < m->cols; j++) {//將行列互換
			T->data[j][i] = m->data[i][j];//將原矩陣的第 i 行第 j 列元素賦值給轉置矩陣的第 j 行第 i 列
        }
    }
    return T;
}

// 使用高斯-約旦消元法求逆矩陣
Matrix* inverse_matrix(const Matrix* m) {
    // 1. 檢查是否為方陣
    if (m->rows != m->cols) {
        printf("Error: Inverse can only be calculated for a square matrix.\n");
        return NULL;
    }

    // 2. 檢查行列式是否為 0 (行列式為0的奇異矩陣不可逆)
    double det_val = determinant(m);
    if (fabs(det_val) < 1e-9) {
        printf("Error: Determinant is zero. Matrix is singular and has no inverse.\n");
        return NULL;
    }

    int n = m->rows;
    // 3.創建增廣矩陣 [A | I]
    Matrix* aug = create_matrix(n, 2 * n);
    if (aug == NULL) return NULL;

    // 初始化增廣矩陣
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug->data[i][j] = m->data[i][j]; // 左邊放原矩陣 A
        }
        for (int j = n; j < 2 * n; j++) {
            // 右邊放單位矩陣 I (對角線為1，其餘為0)
            aug->data[i][j] = (i == (j - n)) ? 1.0 : 0.0;
        }
    }

    // 高斯-約旦消元循環
    for (int i = 0; i < n; i++) {
        // 4. 選主元 (Pivoting)：在當前列 i 中，找絕對值最大的行
        int pivot = i;
        for (int k = i + 1; k < n; k++) {
            if (fabs(aug->data[k][i]) > fabs(aug->data[pivot][i])) {
                pivot = k;
            }
        }

        // 5. 如果主元不在當前行，為了數值穩定性交換兩行
        if (pivot != i) {
            double* temp = aug->data[i];
            aug->data[i] = aug->data[pivot];
            aug->data[pivot] = temp;
        }

        // 6. 歸一化：將主元行除以主元的值，使主對角線元素變為 1
        double pivot_val = aug->data[i][i];
        if (fabs(pivot_val) < 1e-9) {
            free_matrix(aug);
            return NULL; // Should not happen if det != 0
        }
        for (int j = 0; j < 2 * n; j++) {
            aug->data[i][j] /= pivot_val;
        }

        // 7. 消元：將該列的其他行消為 0
        for (int k = 0; k < n; k++) {
            if (k != i) {// 跳過自己這行
                double factor = aug->data[k][i];// 消元係數
                for (int j = 0; j < 2 * n; j++) {
                    aug->data[k][j] -= factor * aug->data[i][j];
                }
            }
        }
    }

    // 8. 提取結果：從增廣矩陣的右半部分取出逆矩陣
    Matrix* inv = create_matrix(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inv->data[i][j] = aug->data[i][j + n];// 取右半邊
        }
    }

    free_matrix(aug);// 釋放增廣矩陣
    return inv;
}

// 矩陣求秩 (使用高斯消元法化為行階梯形)
double rank_matrix(const Matrix* m) {
    if (m == NULL) return 0;

    // 複製矩陣以免破壞原數據
    Matrix* temp = copy_matrix(m);
    if (temp == NULL) return 0;

    int rank = 0;
    int rows = temp->rows;
    int cols = temp->cols;

    for (int j = 0; j < cols && rank < rows; j++) {
        // 在當前列 j 中，從 rank 行開始尋找非零元素
        int pivot = rank;
        while (pivot < rows && fabs(temp->data[pivot][j]) < 1e-9) {
            pivot++;
        }

        if (pivot < rows) {
            // 交換行
            if (pivot != rank) {
                double* t = temp->data[rank];
                temp->data[rank] = temp->data[pivot];
                temp->data[pivot] = t;
            }

            // 消元
            for (int i = rank + 1; i < rows; i++) {
                if (fabs(temp->data[i][j]) > 1e-9) {
                    double factor = temp->data[i][j] / temp->data[rank][j];
                    for (int k = j; k < cols; k++) {
                        temp->data[i][k] -= factor * temp->data[rank][k];
                    }
                }
            }
            rank++;
        }
    }

    free_matrix(temp);
    return (double)rank;
}


// 矩陣計算器主菜單函數
float matrix_calculator(user* u_current, user** u_list_ptr, int* user_count_ptr) {
    int rows_a, cols_a, rows_b, cols_b;
    int choice;
    Matrix* A = NULL, * B = NULL, * R = NULL; // 定義三個矩陣指針

    while (1) { // 無限循環，直到用戶選擇退出
        printf("\n--- Matrix Calculator ---\n");
        printf("Current User: %s (Score: %d)\n", u_current->name, u_current->score);
        printf("1. Determinant (Square Matrix)\n");
        printf("2. Addition (A + B)\n");
        printf("3. Subtraction (A - B)\n");
        printf("4. Multiplication (A * B)\n");
        printf("5. Transpose (A^T)\n");
        printf("6. Inverse (Square Matrix)\n");
        printf("7. Rank\n");
        printf("8. Back to Main Menu\n");
        printf("Your choice: ");

        // 處理 scanf 警告，並增加輸入驗證
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        if (choice == 8) {
            break;
        }

        // 通用输入逻辑 
        // 根據選項判斷需要輸入 1 個還是 2 個矩陣
        if (choice >= 1 && choice <= 7) {
            if (choice == 1 || choice == 5 || choice == 6 || choice == 7) {
                // 單矩陣操作
                // 1. 詢問大小 2. 創建矩陣 3. 調用 input_matrix 填值
                printf("Enter rows and columns for Matrix A: (Such as 3 3 = 3*3Matrix)");
                if (scanf("%d %d", &rows_a, &cols_a) != 2) {
                    printf("Invalid input.\n"); while (getchar() != '\n'); continue;
                }
                A = create_matrix(rows_a, cols_a);
                if (A) input_matrix(A, "A");
            }
            else if (choice >= 2 && choice <= 4) {
                 // 雙矩陣操作
                 // 對 A 和 B 分別執行：詢問大小 -> 創建 -> 填值
                printf("Enter rows and columns for Matrix A: ");
                if (scanf("%d %d", &rows_a, &cols_a) != 2) {
                    printf("Invalid input.\n"); while (getchar() != '\n'); continue;
                }
                A = create_matrix(rows_a, cols_a);
                if (A) input_matrix(A, "A");

                printf("Enter rows and columns for Matrix B: ");
                if (scanf("%d %d", &rows_b, &cols_b) != 2) {
                    printf("Invalid input.\n"); while (getchar() != '\n');
                    free_matrix(A); A = NULL; // 釋放A防止內存洩漏
                    continue;
                }
                B = create_matrix(rows_b, cols_b);
                if (B) input_matrix(B, "B");
            }
        }
        // 核心計算邏輯 (Switch Case)
        switch (choice) {
        case 1: // 行列式
            if (A) {
                double det_val = determinant(A);
                if (!isnan(det_val)) {
                    printf("\nDeterminant of A: %.3lf\n", det_val);
                }
            }
            break;
        case 2: // 矩陣加法
            R = add_matrices(A, B);// 將結果存入 R
            print_matrix(R, "A + B");// 打印 R
            break;
        case 3: //矩陣減法
            R = subtract_matrices(A, B);
            print_matrix(R, "A - B");
            break;
        case 4: //矩陣乘法
            R = multiply_matrices(A, B);
            print_matrix(R, "A * B");
            break;
        case 5: //矩陣轉置
            R = transpose_matrix(A);
            print_matrix(R, "A^T");
            break;
        case 6: //求逆矩陣
            if (A) {
                R = inverse_matrix(A);
                print_matrix(R, "A^-1");
            }
            break;
        case 7: //求矩陣的秩
            if (A) {
                double rank_val = rank_matrix(A);
                if (rank_val >= 0) {
                    printf("\nRank of A: %.0lf\n", rank_val);
                }
            }
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
        //內存清理
        //每次運算完，必須釋放本次使用的矩陣，否則下一次循環會覆蓋指針導致內存洩漏
        if (R) { free_matrix(R); R = NULL; }
        if (A) { free_matrix(A); A = NULL; }
        if (B) { free_matrix(B); B = NULL; }
    }

    return 0;
}

//练习题计算游戏
void matrix_practice_game(user* u_current) {
    srand((unsigned int)time(NULL)); //使用當前時間作為種子初始化隨機數生成器
    int a, b, c, d;// 2x2 矩陣的四個元素
    int correct_answer;//函數計算出的正確答案
    int user_answer;//用戶輸入的計算結果

    printf("\n*** 2x2 Determinant Practice Game ***\n");
    printf("Current Score: %d\n", u_current->score);

    // 生成 -10 到 10 之間的隨機數
    // rand() % 21 生成 0~20，減去 10 變成 -10~10
    a = (rand() % 21) - 10;
    b = (rand() % 21) - 10;
    c = (rand() % 21) - 10;
    d = (rand() % 21) - 10;

    correct_answer = a * d - b * c;// 計算正確答案 (ad - bc)

    // 打印題目
    printf("\nCalculate the determinant of the following 2x2 matrix:\n");
    printf("| %4d %4d |\n", a, b);
    printf("| %4d %4d |\n", c, d);

    // 讀取用戶答案
    printf("Your answer: ");
    if (scanf("%d", &user_answer) != 1) {//處理輸入錯誤情況
        printf("Invalid input. Please enter an integer.\n");
        while (getchar() != '\n');
        return;
    }

    // 判斷並更新分數
    if (user_answer == correct_answer) {
        u_current->score += 10; //答對加10分
        printf("Correct! +10 points. Current Score: %d\n", u_current->score);
    }
    else {
        u_current->score -= 5; // 答錯扣 5 分
        if (u_current->score < 0) u_current->score = 0; //最低扣到0分
        printf("Wrong. The correct answer is %d. -5 points. Current Score: %d\n", correct_answer, u_current->score);
    }
}