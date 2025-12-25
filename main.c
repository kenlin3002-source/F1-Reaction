#include <stdio.h>
#include <time.h>    // 用來計時
#include <stdlib.h>  // 用來產生隨機數
#include "rlutil.h"  // 你的介面函式庫

// 畫出 5 個燈號的函式
// stage 代表現在亮到第幾顆燈 (0=全暗, 1=亮1顆... 5=全亮)
void drawLights(int stage) {
    int startX = 35; // 燈號在螢幕水平位置
    int y = 10;      // 燈號在螢幕垂直位置

    // 畫 5 個燈
    for (int i = 0; i < 5; i++) {
        locate(startX + (i * 6), y); // 每個燈相隔 6 個字元

        if (i < stage) {
            setColor(RED);  // 亮紅燈
            printf("(@)");  // C 語言用 printf
        } else {
            setColor(GREY); // 沒亮是灰色
            printf("( )");
        }
    }
    resetColor(); // 重置顏色
}

int main() {
    // 1. 初始化隨機數種子
    srand(time(NULL));
    hidecursor(); // 隱藏游標

    while (1) { // C 語言沒有 true，用 1 代表無窮迴圈
        
        // --- 階段 1: 準備起跑 ---
        cls(); // 清除螢幕
        locate(38, 8);
        printf("F1 Reaction Test");
        
        drawLights(0); // 一開始全暗
        msleep(1000);  // 等待 1000 毫秒

        int jumpStart = 0; // C 語言用 0 代表 false

        // --- 階段 2: 紅燈依序亮起 (1~5) ---
        for (int i = 1; i <= 5; i++) {
            drawLights(i);
            msleep(1000);

            // 檢查有沒有偷跑
            if (kbhit()) {
                getkey(); // 把按鍵吃掉
                jumpStart = 1; // 標記偷跑
                break;
            }
        }

        // --- 階段 3: 隨機等待 (燈全亮後，等 0.2 ~ 3 秒才熄滅) ---
        if (!jumpStart) {
            int waitTime = 200 + rand() % 2800; 
            
            // 手動計時等待
            clock_t waitStart = clock();
            while ((clock() - waitStart) * 1000 / CLOCKS_PER_SEC < waitTime) {
                if (kbhit()) {
                    getkey();
                    jumpStart = 1;
                    break;
                }
            }
        }

        // --- 階段 4: 判定結果 ---
        if (jumpStart) {
            // 偷跑
            setColor(RED);
            locate(35, 12);
            printf("JUMP START! (False Start)");
            resetColor();
        } else {
            // --- 正常起跑：燈滅 GO! ---
            cls();
            setBackgroundColor(GREEN); // 背景變綠
            cls(); 
            locate(40, 10);
            setColor(WHITE);
            printf("GO! GO! GO!");
            
            // 開始計時
            clock_t startTime = clock();

            // 等待按鍵
            while (!kbhit()) {
                // 死等
            }
            getkey(); // 抓到按鍵

            // 結束計時
            clock_t endTime = clock();
            setBackgroundColor(BLACK); // 恢復背景
            cls();

            // 計算秒數
            double reactionTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;

            // 顯示成績
            locate(35, 10);
            printf("Your Reaction Time:");
            locate(42, 12);
            
            // 根據成績給顏色
            if (reactionTime < 0.3) setColor(GREEN);
            else if (reactionTime < 0.5) setColor(YELLOW);
            else setColor(RED);
            
            // %.4f 代表顯示到小數點後 4 位
            printf("%.4f seconds", reactionTime);
        }

        // --- 階段 5: 詢問重玩 ---
        resetColor();
        locate(30, 15);
        printf("Press SPACE to try again, or ESC to quit.");
        
        while(1) {
            if (kbhit()) {
                int k = getkey();
                if (k == KEY_ESCAPE) return 0; // 按 ESC 離開
                if (k == KEY_SPACE) break;     // 按空白鍵跳出迴圈重玩
            }
        }
    }

    return 0;
}