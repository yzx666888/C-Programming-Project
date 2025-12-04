#define _CRT_SECURE_NO_WARNINGS
//防止重複引用：
//作用： 如果项目中有多個 .c 文件都引用了這個頭文件，沒有這兩行會導致編譯器報錯（重複定義錯誤）。
//邏輯： 檢查 LINEAR_ALGEBRAIC_MATRIX_CALCULATOR_H 是否未定義。如果是，則定義它並繼續讀取內容；如果已定義，則跳過所有內容直到 #endif。
#ifndef LINEAR_ALGEBRAIC_MATRIX_CALCULATOR_H
#define LINEAR_ALGEBRAIC_MATRIX_CALCULATOR_H

#include<stdio.h>
#include<stdlib.h>

//建立用戶結構體
typedef struct {
	int id;
	char name[30];
	int score;
}user;

// 矩陣結構體
typedef struct {
	int rows; //行數
	int cols; //列數
	double** data; // 指向矩阵元素的指针
	/*
	要創建大小不固定的動態矩陣，使用二級指針。
	data 指向一個指標陣列（每一行），而每個指標又指向具體的 double 數值陣列（每一列的元素）。
	作用： 允許程式創建任意大小的矩陣（例如 3x3 或 10x10），而不受固定數組大小的限制。
	*/
} Matrix;

// 函数声明
//矩陣計算器的主選單入口函數,參數包含了當前用戶指針u_current，以及用戶列表的指針u_list_ptr，以便在需要時存取全局數據。
float matrix_calculator(user* u_current, user** u_list_ptr, int* user_count_ptr);

//2x2 行列式練習小遊戲的入口函數，它接收 user* u_current，因為遊戲結束後需要修改該用戶的 score（分數）。
void matrix_practice_game(user* u_current);

// 矩阵操作函数声明
//負責 malloc 分配內存，返回一個新的矩陣指針。
Matrix* create_matrix(int rows, int cols);

//負責 free 釋放內存，防止內存洩漏
void free_matrix(Matrix* m);

//處理用戶輸入，填入矩陣數值。
void input_matrix(Matrix* m, const char* name);

//將矩陣輸出到屏幕上
void print_matrix(const Matrix* m, const char* name);

//計算行列式,返回 double 數值
double determinant(const Matrix* m);

//矩陣加減乘（返回一個新的 Matrix* 結果矩陣）
Matrix* add_matrices(const Matrix* A, const Matrix* B);
Matrix* subtract_matrices(const Matrix* A, const Matrix* B);
Matrix* multiply_matrices(const Matrix* A, const Matrix* B);

//矩陣轉置
Matrix* transpose_matrix(const Matrix* m);

//計算矩陣的秩
double rank_matrix(const Matrix* m);
//計算逆矩陣
Matrix* inverse_matrix(const Matrix* m);

#endif // LINEAR_ALGEBRAIC_MATRIX_CALCULATOR_H