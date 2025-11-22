#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 游戏常量定义
#define ROWS 10      // 棋盘行数
#define COLS 10      // 棋盘列数
#define MINES 10     // 地雷数量

// 格子状态定义
#define MINE -1      // 地雷
#define UNOPENED 0   // 未翻开
#define OPENED 1     // 已翻开
#define FLAGGED 2    // 已标记

// 游戏数据结构
typedef struct {
    int grid[ROWS][COLS];     // 存储地雷位置和数字信息
    int status[ROWS][COLS];   // 存储格子状态（未翻开、已翻开、已标记）
} GameBoard;

// 函数实现
// 初始化游戏棋盘
void initBoard(GameBoard *board) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board->grid[i][j] = 0;      // 初始化为0，表示没有地雷
            board->status[i][j] = UNOPENED;  // 所有格子初始状态为未翻开
        }
    }
}

// 随机布置地雷，确保第一次点击的位置及其周围没有地雷
void placeMines(GameBoard *board, int firstRow, int firstCol) {
    int i, j, count = 0;
    srand(time(NULL));  
    
    while (count < MINES) {
        i = rand() % ROWS;
        j = rand() % COLS;
        
        // 确保不在第一次点击的位置及其周围放置地雷
        if (board->grid[i][j] != MINE && 
            !(i >= firstRow - 1 && i <= firstRow + 1 && 
              j >= firstCol - 1 && j <= firstCol + 1)) {
            board->grid[i][j] = MINE;
            count++;
        }
    }
}

// 计算每个格子周围的地雷数量
void calculateNumbers(GameBoard *board) {
    int i, j, count, x, y;
    
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            // 如果当前格子是地雷，跳过计算
            if (board->grid[i][j] == MINE) {
                continue;
            }
            
            count = 0;  // 重置地雷计数器
            
            // 检查周围8个方向
            for (x = -1; x <= 1; x++) {
                for (y = -1; y <= 1; y++) {
                    // 确保坐标在棋盘范围内且不是当前格子
                    if ((i + x >= 0 && i + x < ROWS) && 
                        (j + y >= 0 && j + y < COLS) && 
                        !(x == 0 && y == 0)) {
                        
                        // 如果周围有地雷，计数器加1
                        if (board->grid[i + x][j + y] == MINE) {
                            count++;
                        }
                    }
                }
            }
            
            // 设置当前格子的值为周围地雷数量
            board->grid[i][j] = count;
        }
    }
}

// 显示游戏棋盘
void displayBoard(GameBoard *board, int gameOver) {
    int i, j;
    system("cls");
    
    printf("  ");  // 左上角空格
    // 显示列号
    for (j = 0; j < COLS; j++) {
        printf("%d ", j);
    }
    printf("\n");
    
    // 显示棋盘
    for (i = 0; i < ROWS; i++) {
        printf("%d ", i);  // 显示行号
        for (j = 0; j < COLS; j++) {
            if (board->status[i][j] == FLAGGED) {
                printf("F ");  // 已标记
            } else if (board->status[i][j] == UNOPENED && !gameOver) {
                printf("# ");  // 未翻开
            } else {
                if (board->grid[i][j] == MINE) {
                    printf("* ");  // 地雷
                } else if (board->grid[i][j] == 0) {
                    printf("  ");  // 周围没有地雷
                } else {
                    printf("%d ", board->grid[i][j]);  // 显示周围地雷数量
                }
            }
        }
        printf("\n");
    }
}

// 翻开格子（递归实现自动翻开周围无地雷的格子）
int openCell(GameBoard *board, int row, int col) {
    // 检查坐标是否有效
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }
    
    // 如果已经翻开或已标记，不做处理
    if (board->status[row][col] == OPENED || board->status[row][col] == FLAGGED) {
        return 0;
    }
    
    // 翻开格子
    board->status[row][col] = OPENED;
    
    // 如果踩雷，返回1表示游戏结束
    if (board->grid[row][col] == MINE) {
        return 1;
    }
    
    // 如果当前格子周围没有地雷，递归翻开周围的格子
    if (board->grid[row][col] == 0) {
        int x, y;
        for (x = -1; x <= 1; x++) {
            for (y = -1; y <= 1; y++) {
                if (x != 0 || y != 0) {  // 排除自身
                    openCell(board, row + x, col + y);
                }
            }
        }
    }
    
    return 0;  // 没有踩雷
}

// 标记或取消标记地雷
void flagCell(GameBoard *board, int row, int col) {
    // 检查坐标是否有效
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    
    // 只能标记未翻开的格子
    if (board->status[row][col] == UNOPENED) {
        board->status[row][col] = FLAGGED;
    } else if (board->status[row][col] == FLAGGED) {
        board->status[row][col] = UNOPENED;  // 取消标记
    }
}

// 检查玩家是否获胜（所有非地雷格子都被翻开）
int checkWin(GameBoard *board) {
    int i, j;
    
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            // 如果有非地雷格子未翻开，则游戏未结束
            if (board->grid[i][j] != MINE && board->status[i][j] != OPENED) {
                return 0;  // 游戏未结束
            }
        }
    }
    
    return 1;  // 所有非地雷格子都已翻开，游戏获胜
}

int main() {
    GameBoard board;
    int gameOver = 0;
    int win = 0;
    int row, col;
    char action;
    int firstClick = 1;  // 标记是否是第一次点击
    
    // 初始化游戏棋盘
    initBoard(&board);
    
    printf("=== 扫雷游戏 ===\n");
    printf("操作说明：\n");
    printf("o 行 列 - 翻开格子\n");
    printf("f 行 列 - 标记/取消标记地雷\n");
    printf("退出游戏请按 Ctrl+C\n\n");
    
    // 显示初始棋盘
    displayBoard(&board, 0);
    
    // 游戏主循环
    while (!gameOver && !win) {
        printf("请输入操作 (o/f 行 列): ");
        scanf(" %c %d %d", &action, &row, &col);
        
        // 第一次点击时布置地雷
        if (firstClick && action == 'o') {
            placeMines(&board, row, col);
            calculateNumbers(&board);
            firstClick = 0;
        }
        
        if (action == 'o') {  // 翻开格子
            if (firstClick) {
                // 确保第一次点击一定不会踩雷
                firstClick = 0;
            }
            gameOver = openCell(&board, row, col);
        } else if (action == 'f') {  // 标记地雷
            if (firstClick) {
                // 第一次点击如果是标记操作，不触发地雷布置
                printf("请先翻开一个格子开始游戏\n");
                system("pause");
                continue;
            }
            flagCell(&board, row, col);
        }
        
        // 显示棋盘
        displayBoard(&board, gameOver);
        
        // 检查是否获胜
        if (!gameOver) {
            win = checkWin(&board);
        }
    }
    
    // 游戏结束显示结果
    if (gameOver) {
        printf("很遗憾，你踩到地雷了！游戏结束。\n");
    } else if (win) {
        printf("恭喜你，成功扫雷！游戏胜利。\n");
    }
    
    printf("按任意键继续...\n");
    system("pause");
    
    return 0;
}
