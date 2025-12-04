#ifndef USER_DATA_MANAGER_H
#define USER_DATA_MANAGER_H
//防止報錯重複定義

#include "Linear Algebraic Matrix Calculator.h" // 包含user结构体

// 定义加密密钥
#define ENCRYPTION_KEY "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*"
#define KEY_LENGTH 68 // 密钥长度

// 存檔文件名
#define SAVE_FILE_NAME "save.lac"

// 存储用户信息的结构体，用于存檔文件
//為了文件讀寫的標準化專門定義，確保寫入硬盤的數據塊大小是固定的
typedef struct {
    int id;
    char name[30];
    int score;
} UserSaveData;

// 函数声明
void Encryption(const char* KEY, int* encryption, const char* input, int length);
//輸入：密鑰 (KEY)、原始數據 (input)、數據長度 (length)。
//輸出：通過指針 encryption 傳回加密後的整數數組。

void Decryption(const char* KEY, char* decryption_output, const int* encryption, int length);
//輸入：密鑰、加密數據(encryption)、長度。
//輸出：通過指針 decryption_output 傳回解密後的原始字符數據。

int save_user_data(const user* u_current, const user* u_list, int count);
//負責將當前用戶列表 (u_list) 加密並寫入文件。返回 int (1 或 0) 表示成功或失敗。

user* load_user_data(int* user_count, user* u_current);
//負責從文件讀取數據，解密並重建用戶列表。load_user_data是一個指針，函數會修改這個值來告訴調用者總共讀取了多少個用戶。

void print_score_histogram(const user* u_list, int n);
//接收用戶列表(u_list) 和數量(n)，打印成績分佈直方圖。

void print_score_ranking(const user* u_list, int n, const char* current_user_name);
//接收用戶列表，進行排序並打印排名表。current_user_name 用於在排名中標記出當前登錄的用戶（例如加個 * 號）。

#endif // USER_DATA_MANAGER_H