#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include"Linear Algebraic Matrix Calculator.h"
#include"user_data_manager.h" 

/*
存放所有已加載用戶數據的動態數組
定義一個名為 g_user_list 的指針，類型是 user*（指向 user 結構體的指針）並初始化為 空指針NULL。

*/
user* g_user_list = NULL;
int g_user_count = 0; //用來記錄當前 g_user_list 中存儲了多少個用戶，同時作為遍歷時for循環的終止條件
int next_user_id = 1; //下一個新註冊的用戶獲得的id


int main() {
	user* u = (user*)malloc(sizeof(user));
	if (u == NULL) { //檢測有沒有成功開內存
		printf("Memory allocation error for user.\n");
		return 1;
	}
	u->id = 0; //讓新開的用戶節點的id和score都是0
	u->score = 0;

	printf("==========================================\n");
	printf("  Linear Algebraic Matrix Calculator\n");
	printf("==========================================\n");
	printf("Create/Login User\nInput the user's name:");
	// 簡單處理返回值警告
	if (scanf("%s", u->name) != 1) {
		printf("Input error.\n");
		free(u);
		return 1;
	}

	g_user_list = load_user_data(&g_user_count, u); //調用load_user_data函數讀取用戶數據，給user資料型的全域變數g_user_list，作為程序後面讀取用戶時的用戶資料列表
	//&g_user_count：取全域變數g_user_count的地址，傳指針，函數讀取到多少個用戶，g_user_count 就會變成多少
	//u：傳遞當前用戶結構體的指針u，函數內部會檢查讀取到的用戶列表中，是否包含當前登錄的用戶名（u->name）。如果找到了，函數會把存檔中的 id 和 score 更新到這個 u 指向的結構體中。
	//函數執行完畢後，會返回一個指向 user 結構體數組的指針（即加載好的所有用戶列表）。
	// 這個指針被賦值給了全局變量 g_user_list,這樣程序在後續的操作中（比如排名、存檔）就可以通過 g_user_list 訪問到所有用戶的數據了。
	//通過g_user_list訪問內部數據：獲取第一個用戶的名字：g_user_list[0].name、獲取第二個用戶的分數：g_user_list[1].score
	if (u->id == 0) {
		printf("New user detected. Welcome, %s!\n", u->name);//如果沒創建過用戶
		u->id = (g_user_count > 0) ? g_user_list[g_user_count - 1].id + 1 : 1;//三目運算符，為新的用戶分配一個唯一 ID
		//(g_user_count > 0) ? g_user_list[g_user_count - 1].id + 1如果當前有用戶，則讓新用戶的id=當前最大用戶id+1
		//g_user_count是全局變量，記錄了程序從存檔中成功加載的現有用戶的總數,g_user_count > 0即有現存用戶，那麼g_user_list[g_user_count - 1].id + 1
		//然動態列表g_user_list中的最後一個用戶（下標g_user_count-1）的列表中的id+1作為新用戶的id

		//: 1 否則（即目前g_user_count == 0，沒有現存用戶）讓目前新開的第一個用戶id設定為1
		u->score = 0; //新建用戶時肯定沒玩過計算小游戲，分數設置為0

		//使用realloc檢查並擴展內存空間，使用temp作為寄存指針
		user* temp = (user*)realloc(g_user_list, (g_user_count + 1) * sizeof(user)); 
		//錯誤處理，沒realloc成功則返回報錯信息
		if (temp == NULL) {
			printf("Error: Failed to reallocate memory for new user.\n");
			free(u);
			if (g_user_list) free(g_user_list);
			return 1;
		}
		//因為realloc擴展後的內存空間的起始地址，可能跟原本地址相同，也可能不同
		//所以需要讓原本的g_user_list=temp
		g_user_list = temp;

		//把新創建的用戶的實際內容*u給g_user_list[g_user_count]
		g_user_list[g_user_count] = *u;
		g_user_count++; //總用戶數量增加1
	}
	else {//如果原本有用戶
		printf("Welcome back, %s! Your current score is %d.\n", u->name, u->score);
	}


	int choice; //選項變數
	while (1) { //主程序選項菜單
		printf("\n------------------------------------------\n");
		printf("Enter numbers to select the desired function:\n");
		printf("1. Display/Manage User Info & Ranking\n");
		printf("2. Linear Algebraic Matrix Calculator\n");
		printf("3. 2x2 Determinant Practice Game\n");
		printf("4. Exit\n");
		printf("Your choice: ");

		//檢查 scanf 返回值，scanf如果成功輸入則會返回1，否則說明輸入失敗，返回報錯信息
		if (scanf("%d", &choice) != 1) {
			printf("Invalid input. Please enter a number.\n");
			while (getchar() != '\n'); // 清空緩衝區
			continue;
		}

		if (choice == 1) { //如果用戶選擇用戶管理功能
			int sub_choice; //子菜單選項變數
			while (1) {
				printf("\n--- User Management ---\n");
				printf("1. Display Current User Info (Name: %s, Score: %d)\n", u->name, u->score);
				printf("2. Display All User Score Ranking\n");
				printf("3. Display Score Histogram\n");
				printf("4. Back to Main Menu\n");
				printf("Your choice: ");

				if (scanf("%d", &sub_choice) != 1) { //檢測是否成功輸入選項
					printf("Invalid input.\n");
					while (getchar() != '\n');
					continue;
				}

				if (sub_choice == 1) { //顯示用戶信息
					printf("User ID: %d\nUser Name: %s\nUser Score: %d\n", u->id, u->name, u->score);
				}
				else if (sub_choice == 2) { //調用print_score_ranking函數，顯示用戶排名
					print_score_ranking(g_user_list, g_user_count, u->name);
				}
				else if (sub_choice == 3) { //調用print_score_histogram函數，顯示用戶成績分佈的直方圖
					print_score_histogram(g_user_list, g_user_count);
				}
				else if (sub_choice == 4) { //返回上級菜單
					break;
				}
				else { //錯誤輸入，提示用戶重新輸入
					printf("Invalid choice. Please try again.\n");
				}
			}
		}
		else if (choice == 2) { //用戶選擇使用線性代數矩陣計算器
			matrix_calculator(u, &g_user_list, &g_user_count);
		}
		else if (choice == 3) { //用戶選擇玩練習遊戲
			matrix_practice_game(u);
			for (int i = 0; i < g_user_count; i++) {
				if (strcmp(g_user_list[i].name, u->name) == 0) {
					g_user_list[i].score = u->score;
					break;
				}
			}
		}
		else if (choice == 4) { //用戶選擇退出
			printf("\nSaving user data to %s...\n", SAVE_FILE_NAME);
			if (save_user_data(u, g_user_list, g_user_count)) {
				printf("Save successful.\n");
			}
			else {
				printf("Save failed.\n");
			}
			printf("Exiting program.\n");
			break;
		}
		else {
			printf("Invalid choice. Please try again.\n");
		}
	}

	free(u); //從內存中釋放當前用戶數據
	if (g_user_list) free(g_user_list); //釋放全體用戶數據列表g_user_list

	return 0;
}