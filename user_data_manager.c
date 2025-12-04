#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "user_data_manager.h"

//異或加密/解密實現：
/*
* 加密函数
參數：接收密鑰 KEY，輸出的整數數組指針 encryption，原始數據 input，以及數據長度 length。
核心邏輯 (^)：使用 XOR (異或) 運算。
原理：如果 A ^ K = B，那麼 B ^ K = A。這意味著用同一個密鑰做兩次異或運算就能還原數據。
KEY[i % KEY_LENGTH]：因為數據通常比密鑰長，這裡使用取模運算 (%) 讓密鑰循環使用。
*/
void Encryption(const char* KEY, int* encryption, const char* input, int length) {
    for (int i = 0; i < length; i++) {
        encryption[i] = (input[i] ^ KEY[i % KEY_LENGTH]);
    }
}

/*
解密函数
邏輯：與加密完全相反。讀取 int 類型的加密數據，與密鑰進行異或，然後強制轉換回 (char)。
decryption_output[length] = '\0'; C 語言的字符串必須以空字符 \0 結尾，這裡手動添加它以防止亂碼。
*/ 
void Decryption(const char* KEY, char* decryption_output, const int* encryption, int length) {
    for (int i = 0; i < length; i++) {
        decryption_output[i] = (char)(encryption[i] ^ KEY[i % KEY_LENGTH]);
    }
    decryption_output[length] = '\0';
}

// 存檔文件讀取/寫入 
int save_user_data(const user* u_current, const user* u_list, int count) {
    FILE* file = fopen(SAVE_FILE_NAME, "wb"); // 以 "wb" (二進制寫入) 模式打開文件
    if (file == NULL) { //檢查是否寫入成功
        printf("Error: Could not open %s for writing.\n", SAVE_FILE_NAME);
        return 0;
    }

    if (fwrite(&count, sizeof(int), 1, file) != 1) { //1. 先寫入用戶總數
        printf("Error: Failed to write user count.\n");
        fclose(file);
        return 0;
    }

    for (int i = 0; i < count; i++) { //2. 循環寫入每個用戶的數據
        const UserSaveData* u_to_save = (const UserSaveData*)&u_list[i]; // 獲取當前要保存的用戶結構體指針
        int struct_size = sizeof(UserSaveData);

        char* byte_stream = (char*)u_to_save;// 將結構體視為字符流 (byte stream)
        int* encrypted_data = (int*)malloc(struct_size * sizeof(int)); // 分配內存給加密後的數據
        if (encrypted_data == NULL) { //空間不够，寫入失敗
            printf("Error: Memory allocation failed for encryption.\n");
            fclose(file);
            return 0;
        }
        // 執行加密：將結構體的原始字節 -> 加密成 int 數組
        Encryption(ENCRYPTION_KEY, encrypted_data, byte_stream, struct_size);
        // 將加密後的數據寫入文件
        if (fwrite(encrypted_data, sizeof(int), struct_size, file) != struct_size) {
            printf("Error: Failed to write encrypted user data for user %d.\n", i + 1);
            free(encrypted_data);
            fclose(file);
            return 0;
        }

        free(encrypted_data);// 釋放臨時內存
    }

    fclose(file);//關閉文件
    return 1;//返回寫入成功
}

user* load_user_data(int* user_count, user* u_current) { //讀取用戶數據函數
    FILE* file = fopen(SAVE_FILE_NAME, "rb"); // 以 "rb" (二進制讀取) 模式打開
    *user_count = 0;
    user* u_list = NULL;

    if (file == NULL) {//沒找到存檔返回通知
        printf("Save file not found. Creating new save file when exiting.\n");
        return NULL;
    }

    if (fread(user_count, sizeof(int), 1, file) != 1) {// 1. 讀取用戶總數
        printf("Error: Failed to read user count or file is empty.\n");
        fclose(file);
        return NULL;
    }

    if (*user_count > 0) {// 根據總數，一次性分配所有用戶所需的內存 (calloc 會自動初始化為0)
        u_list = (user*)calloc(*user_count, sizeof(user));
        if (u_list == NULL) {
            printf("Error: Memory allocation failed for user list.\n");
            fclose(file);
            return NULL;
        }

        int struct_size = sizeof(UserSaveData);
        for (int i = 0; i < *user_count; i++) {// 2. 循環讀取每個用戶
            // 分配緩衝區來暫存從文件讀出的加密數據
            int* encrypted_data = (int*)malloc(struct_size * sizeof(int));
            if (encrypted_data == NULL) {
                printf("Error: Memory allocation failed for decryption.\n");
                free(u_list);
                fclose(file);
                return NULL;
            }

            if (fread(encrypted_data, sizeof(int), struct_size, file) != struct_size) {// 從文件讀取
                printf("Error: Failed to read encrypted user data for user %d.\n", i + 1);
                free(encrypted_data);
                free(u_list);
                fclose(file);
                return NULL;
            }

            char* decrypted_bytes = (char*)malloc(struct_size + 1);// 分配緩衝區來存放解密後的數據
            if (decrypted_bytes == NULL) {
                printf("Error: Memory allocation failed for decryption buffer.\n");
                free(encrypted_data);
                free(u_list);
                fclose(file);
                return NULL;
            }
            //調用解密函數
            Decryption(ENCRYPTION_KEY, decrypted_bytes, encrypted_data, struct_size);
            // 關鍵步驟：將解密後的字節流直接複製回結構體內存中
            //將解密出來的一堆字節，直接倒進 u_list[i] 的內存空間裡。因為寫入時是按結構體順序寫的，讀取時這樣做能完美還原 id、name 和 score。
            memcpy(&u_list[i], decrypted_bytes, struct_size);
            // 釋放臨時緩衝區
            free(encrypted_data);
            free(decrypted_bytes);
            // 同步當前用戶：如果讀取到的用戶名和當前登錄的用戶名一樣
            // 就把存檔裡的 ID 和分數 賦值給當前用戶 u_current
            if (strcmp(u_list[i].name, u_current->name) == 0) {
                u_current->id = u_list[i].id;
                u_current->score = u_list[i].score;
            }
        }
    }

    fclose(file);//關閉文件輸入輸出流
    return u_list;// 返回加載好的完整用戶列表
}

//輸出排名和直方圖
//降序排序函數
int compare_scores(const void* a, const void* b) {
    user* userA = (user*)a;
    user* userB = (user*)b;
    return (userB->score - userA->score);
}

//
void print_score_ranking(const user* u_list, int n, const char* current_user_name) {
    if (n == 0) {
        printf("\nNo user data available for ranking.\n");
        return;
    }
    // 1. 創建副本：不能直接對原 u_list 排序，否則會打亂 ID 順序
    user* sorted_list = (user*)malloc(n * sizeof(user));
    if (sorted_list == NULL) return;
    memcpy(sorted_list, u_list, n * sizeof(user));
    // 2. 使用標準庫快速排序 (Quick Sort)
    qsort(sorted_list, n, sizeof(user), compare_scores);
    // 3. 打印表格
    printf("\n*** User Score Ranking ***\n");
    printf("Rank | Name                         | Score\n");
    printf("-----|------------------------------|--------\n");
    for (int i = 0; i < n; i++) {//打印表頭
        char marker = (strcmp(sorted_list[i].name, current_user_name) == 0) ? '*' : ' '; // 如果這個排名的人是當前用戶，標記一個 '*'
        printf("%4d%c | %-28s | %6d\n", i + 1, marker, sorted_list[i].name, sorted_list[i].score);
    }
    printf("----------------------------------------------\n");

    free(sorted_list);//釋放副本內存
}

// 輸出*號，用於在輸出成績直方圖print_score_histogram函數中調用
void print_stars(int count) {
    for (int i = 0; i < count; i++) {
        printf("*");
    }
}

//輸出成績直方圖
//使用分桶統計算法，先定義區間，然後遍歷數據將其歸類，最後可視化輸出。
void print_score_histogram(const user* u_list, int n) {
    if (n == 0) {
        printf("\nNo user data available for histogram.\n");
        return;
    }

    int score_bins[11] = { 0 };// 1. 準備 11 個桶子 (Bins)，分別對應 <10分, 10-19分, ..., >=100分

    // 2. 遍歷所有用戶，統計落入各個分數段的人數
    for (int i = 0; i < n; i++) {
        int score = u_list[i].score;
        if (score < 10) score_bins[0]++;
        else if (score >= 10 && score <= 19) score_bins[1]++;
        else if (score >= 20 && score <= 29) score_bins[2]++;
        else if (score >= 30 && score <= 39) score_bins[3]++;
        else if (score >= 40 && score <= 49) score_bins[4]++;
        else if (score >= 50 && score <= 59) score_bins[5]++;
        else if (score >= 60 && score <= 69) score_bins[6]++;
        else if (score >= 70 && score <= 79) score_bins[7]++;
        else if (score >= 80 && score <= 89) score_bins[8]++;
        else if (score >= 90 && score <= 99) score_bins[9]++;
        else if (score >= 100) score_bins[10]++;
    }
    // 3. 打印圖表
    printf("\n*** Score Distribution Histogram ***\n");
    printf("Score Range | Count | Chart\n");
    printf("------------|-------|--------------------------------------\n");

    printf("<10         | %5d | ", score_bins[0]); print_stars(score_bins[0]); printf("\n");
    printf("10-19       | %5d | ", score_bins[1]); print_stars(score_bins[1]); printf("\n");
    printf("20-29       | %5d | ", score_bins[2]); print_stars(score_bins[2]); printf("\n");
    printf("30-39       | %5d | ", score_bins[3]); print_stars(score_bins[3]); printf("\n");
    printf("40-49       | %5d | ", score_bins[4]); print_stars(score_bins[4]); printf("\n");
    printf("50-59       | %5d | ", score_bins[5]); print_stars(score_bins[5]); printf("\n");
    printf("60-69       | %5d | ", score_bins[6]); print_stars(score_bins[6]); printf("\n");
    printf("70-79       | %5d | ", score_bins[7]); print_stars(score_bins[7]); printf("\n");
    printf("80-89       | %5d | ", score_bins[8]); print_stars(score_bins[8]); printf("\n");
    printf("90-99       | %5d | ", score_bins[9]); print_stars(score_bins[9]); printf("\n");
    printf(">=100       | %5d | ", score_bins[10]); print_stars(score_bins[10]); printf("\n");
    printf("--------------------------------------\n");
}