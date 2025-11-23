/*
 * 高效能計算範例：使用數值積分近似 π（無 OpenMP 版本）
 *
 * 功能：
 *  - estimate_pi_naive()    ：一般實作
 *  - estimate_pi_unrolled() ：手動迴圈展開優化版本（高效能）
 *  - 比較兩者時間與 Speedup
 *
 * 編譯方式（TDM-GCC 也可用）：
 *   gcc pi_hpc.c -O2 -o pi_hpc.exe
 *
 * 執行方式：
 *   .\pi_hpc.exe           （預設 n = 100000000）
 *   .\pi_hpc.exe 50000000  （自訂切分次數 n）
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* 取得目前時間（秒），用來量測執行時間 */
double wall_time(void) {
    return (double)clock() / CLOCKS_PER_SEC;
}

/* 一般版本：數值積分近似 π */
double estimate_pi_naive(long long n) {
    double sum = 0.0;

    for (long long i = 0; i < n; ++i) {
        double x = (i + 0.5) / (double)n;      // 區間中點
        sum += 4.0 / (1.0 + x * x);            // f(x) = 4 / (1 + x^2)
    }

    return sum / (double)n;
}

/* 高效能版本：手動迴圈展開（unrolling） */
double estimate_pi_unrolled(long long n) {
    double sum = 0.0;
    long long i = 0;
    const int UNROLL = 4;  // 展開因子：一次處理 4 個迭代

    /* 一次算 4 個區間，減少迴圈控制開銷，提高指令流水線利用率 */
    for (; i + UNROLL - 1 < n; i += UNROLL) {
        double x0 = (i + 0.5) / (double)n;
        double x1 = (i + 1.5) / (double)n;
        double x2 = (i + 2.5) / (double)n;
        double x3 = (i + 3.5) / (double)n;

        sum += 4.0 / (1.0 + x0 * x0);
        sum += 4.0 / (1.0 + x1 * x1);
        sum += 4.0 / (1.0 + x2 * x2);
        sum += 4.0 / (1.0 + x3 * x3);
    }

    /* 收尾：把剩下沒被 4 整除的那幾項算完 */
    for (; i < n; ++i) {
        double x = (i + 0.5) / (double)n;
        sum += 4.0 / (1.0 + x * x);
    }

    return sum / (double)n;
}

int main(int argc, char *argv[]) {
    long long n = 100000000;  // 預設切分次數（運算量很大）

    if (argc >= 2) {
        n = atoll(argv[1]);
        if (n <= 0) {
            printf("輸入的 n 無效，改用預設值 n = 100000000\n");
            n = 100000000;
        }
    }

    printf("=== 高效能計算範例：數值積分近似 π（無 OpenMP） ===\n");
    printf("切分次數 n = %lld\n\n", n);

    /* 一般版本 */
    double t1 = wall_time();
    double pi_naive = estimate_pi_naive(n);
    double t2 = wall_time();
    double time_naive = t2 - t1;

    printf("[Naive   ] pi ≈ %.12f, time = %.6f s\n", pi_naive, time_naive);

    /* 高效能版本（迴圈展開） */
    double t3 = wall_time();
    double pi_unrolled = estimate_pi_unrolled(n);
    double t4 = wall_time();
    double time_unrolled = t4 - t3;

    printf("[Unrolled] pi ≈ %.12f, time = %.6f s\n", pi_unrolled, time_unrolled);

    /* 計算 Speedup 與誤差 */
    double speedup = time_unrolled > 0.0 ? time_naive / time_unrolled : 0.0;
    double diff = pi_unrolled - pi_naive;
    if (diff < 0) diff = -diff;

    printf("\nSpeedup (naive / unrolled) ≈ %.3f x\n", speedup);
    printf("兩種版本結果差異（絕對值）= %.12f\n", diff);

    return 0;
}
