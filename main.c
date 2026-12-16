#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//日本語文字列を扱う際必要
#include <wchar.h>
#include <locale.h>
#define BOARD_WIDTH 7  //横
#define BOARD_HEIGHT 12  //縦
wchar_t space = L'＿';  //背景(何もなし)
wchar_t wall = L'ー';
wchar_t bubbles[] = L"赤緑黄青";
wchar_t bigbomb[] = L"赫碧金蒼";// 黄色の言い方は要議論
wchar_t smallbomb[] = L"れぐいぶ";//英語で呼んだ時の頭文字
int variety = 4;  //色の数

//構造体の宣言
typedef struct point {
    int x;
    int y;
} Point;

typedef struct board {
    wchar_t field[BOARD_HEIGHT][BOARD_WIDTH+1];
} Board;

//バブル表示
void displayfield(Board b, Point p, wchar_t bubble) {    
    b.field[p.y][p.x] = bubble;
    //上の枠表示
    for(int i=0; i<BOARD_WIDTH+1; i++) {
        printf("\x1b[90;100m%lc\x1b[0m", wall);
    }
    printf("\x1b[90;100m%lc\x1b[0m\r\n", wall);
    for(int i = 0; i < BOARD_HEIGHT; ++i) {
        //左の枠表示
        printf("\x1b[90;100m%lc\x1b[0m", wall);
        for(int j=0; j<BOARD_WIDTH; j++) {
            if(b.field[i][j]==space) {
                printf("\x1b[30m%lc\x1b[0m", space);
            } else {
                //文字ごとに色を切り替えて表示
                for(int k=0; k<4; k++) { 
                    if(b.field[i][j]==bubbles[k]) {
                        printf("\x1b[%dm%lc\x1b[0m",31+k, L'〇');
                    }
                    if(b.field[i][j]==smallbomb[k]) {
                        printf("\x1b[%dm%lc\x1b[0m",31+k, L'💣');
                    }
                    if(b.field[i][j]==bigbomb[k]) {
                        printf("\x1b[%dm%lc\x1b[0m",31+k, L'💢');
                    }
                }
            }
        }
        //右の枠表示
        printf("\x1b[90;100m%lc\x1b[0m\r\n", wall);
    }
    //下の枠表示
    for(int i=0; i<BOARD_WIDTH+1; i++) {
        printf("\x1b[90;100m%lc\x1b[0m", wall);
    }
    printf("\x1b[90;100m%lc\x1b[0m\r\n", wall);
}

//せり上がる処理
wchar_t *createfield() {
    static wchar_t arr[BOARD_WIDTH+1];
    for(int i=0; i<BOARD_WIDTH+1; i++) {
        arr[i] = bubbles[rand()%variety];
    }
    arr[BOARD_WIDTH] = L'\0';
    return arr;
}

//3つ以上は消し、4つ以上は爆弾にする処理
void change_bomb(Board *b, int x, int y, wchar_t color){ 
    // p:見つけたやつ　color:対象の色
    //この関数では、b[p.y][p.x]の色を
    //    赤 -> 'r' -> 'R' 
    //のように変化させる
    //'r'を探す -> その上下左右の'赤'を 'r' に変える(この時に最初の'r'を'R'に変える)
    //これを繰り返し、'r'が見つからなくなったら終了
    // -> scan_bomb で'R' をカウントする
    wchar_t bubbles2[] = L"ｒｇｙｂ";
    wchar_t bubbles3[] = L"ＲＧＹＢ";
    int rcount = 1;
    for(int k = 0; k < 4; k++){
        if (color == bubbles[k]){
            b->field[y][x] = bubbles2[k];
            rcount = 1;
            while(rcount != 0){
                rcount = 0;
                //'r'を探す操作は申し訳ないけどしらみつぶしにする。伸びしろも必要
                for(int i = 0; i < BOARD_HEIGHT - 1; i++){
                    for(int j = 0; j < BOARD_WIDTH - 1; j++){
                        if (b->field[i][j] == bubbles2[k]){
                            if(b->field[i - 1][j - 1] == bubbles[k]){
                                b->field[i - 1][j - 1] = bubbles2[k];
                            }
                            if(b->field[i - 1][j + 1] == bubbles[k]){
                                b->field[i - 1][j + 1] = bubbles2[k];
                            }
                            if(b->field[i + 1][j - 1] == bubbles[k]){
                                b->field[i + 1][j - 1] = bubbles2[k];
                            }
                            if(b->field[i + 1][j + 1] == bubbles[k]){
                                b->field[i + 1][j + 1] = bubbles2[k];
                            }
                            b->field[i][j] = bubbles3[k];
                            rcount++;
                        }
                    }
                }
            } 
        }
    }
}

//落とす処理
Board drop(Board b) {
    return b;
}

//ゲームオーバー時の処理
void gameover(int score) {
    system("clear");
    printf("Game Over\n");
    printf("\x1b[100m Score: %d \x1b[0m\r\n", score);
}


int main(int argc, char *argv[]) {

    //変数
    Board b;
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            b.field[i][j] = space;
        }
        b.field[i][BOARD_WIDTH] = L'\0';
    }
    Point p = {.x = 0, .y = 0};
    int c = space;
    wchar_t bubble = bubbles[0];
    int score = 0;
    int turn = 0;  //せり上がるまでのカウント
    int level = 1;  //レベル(1~5、カウントは5-level+1)

    system("/bin/stty raw onlcr");  //enterを押さなくてもキー入力を受け付ける
    setlocale(LC_ALL, "");  //なんかおまじない

    while(1) {
        //表示関連
        system("clear");
        //printf("Press '.' to close\r\n");  
        printf("\x1b[100m Score: %d \x1b[0m\r\n", score);
        printf("\x1b[100m Level: %d \x1b[0m\r\n", level);
        printf("\x1b[100m Turn: %d \x1b[0m\r\n", turn);
        
        //キー入力
        if(c == 'd') {
            p.x++;
            if(p.x >= BOARD_WIDTH) {
                p.x = 0;
            }
        } 
        if(c == 'a') {
            p.x--;
            if(p.x < 0) {
                p.x = BOARD_WIDTH-1;
            }
        }
        if(c == ' ') {
            //落ちる先を検索
            b.field[p.y][p.x] = space;
            int tmp = BOARD_HEIGHT-1;
            while(b.field[tmp][p.x] != space && tmp>0) {
                tmp--;
            }
            if(tmp<=0) {
                //ゲームオーバー
                gameover(score);
                system("/bin/stty cooked");
                return 0;
            } else {
                b.field[tmp][p.x] = bubble;  //バブルを落とす
                turn++;  //せり上がるまでのカウント追加
                //一定ターン経過でレベルアップ
                if((turn%20)==0) {
                    level++;
                }
                //落としたことで3つ揃ったら消す
                change_bomb(&b, p.y, p.x, bubble);
               
                //爆発させる

                //落とす
                drop(b);
                //色抽選
                bubble = bubbles[rand()%variety];
            }
            //下からせり上がる処理
            if(turn%(6-level) == 0) {
                //ゲームオーバーじゃないか確認
                int flg = 0;
                for(int i=0; i<BOARD_WIDTH; i++) {
                    if(b.field[1][i] != space) {
                        gameover(score);
                        exit(0);
                    }
                }
                //1行上にコピー
                for(int i=1; i<BOARD_HEIGHT-1; i++) {
                    wcscpy(b.field[i],b.field[i+1]);
                }
                //最下層を生成
                wcscpy(b.field[BOARD_HEIGHT-1], createfield());
            }
        }

        displayfield(b, p, bubble);

        if ((c = getchar()) == '.') { // '.' を押すと抜ける
            break;
        }
    }

    system("/bin/stty cooked");  // 後始末

    return 0;
}
