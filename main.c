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
wchar_t bubbles2[] = L"ｒｇｙｂ";
wchar_t bubbles3[] = L"ＲＧＹＢ";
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
                        printf("\x1b[%dm%lc\x1b[0m",31+k, L'爆');
                    }
                    if(b.field[i][j]==bigbomb[k]) {
                        printf("\x1b[%dm%lc\x1b[0m",31+k, L'滅');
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

//指定したマスを空白にする(枠外じゃないか、爆弾じゃないか検知)
void vanish(int x, int y, Board *b) {
    wchar_t c = b->field[y][x];
    if(wcschr(smallbomb, c) == NULL && wcschr(bigbomb, c) == NULL && 0 <= x && x < BOARD_WIDTH && 0 <= y && y < BOARD_HEIGHT) {
        b->field[x][y] = space;
    }
}

void s_red(int x, int y, Board *b) {
    for(int i = x - 1; i <= x + 1; i++) {
        for(int j = y - 1; j <= y + 1; j++) {
            vanish(i, j, b);
        }
    }
}
void b_red(int x, int y, Board *b) {
    for(int i = x - 2; i <= x + 2; i++) {
        for(int j = y - 2; j <= y + 2; j++) {
            vanish(i, j, b);
        }
    }
}
void s_greeeen(int x, int y, Board *b) {
    for(int i = 0; i < BOARD_WIDTH; i++) {
        vanish(i, y, b);
    }
}
void b_greeeen(int x, int y, Board *b) {
    for(int i = 0; i < BOARD_WIDTH; i++) {
        vanish(i, y, b);
    }
    for(int i = 0; i < BOARD_HEIGHT; i++) {
        vanish(x, i, b);
    }
}
void sub_blue(int x, int y, Board *b) {
    vanish(x,y,b);
    vanish(x-1,y,b);
    vanish(x+1,y,b);
    vanish(x,y-1,b);
    vanish(x,y+1,b);
}
void s_blue(int x, int y, Board *b) {
    int y1 = 1+rand()%(BOARD_HEIGHT-2);
    int x1 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x1,y1,b);
    int y2 = 1+rand()%(BOARD_HEIGHT-2);
    int x2 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x2,y2,b);
}
void b_blue(int x, int y, Board *b) {
    int y1 = 1+rand()%(BOARD_HEIGHT-2);
    int x1 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x1,y1,b);
    int y2 = 1+rand()%(BOARD_HEIGHT-2);
    int x2 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x2,y2,b);
    int y3 = 1+rand()%(BOARD_HEIGHT-2);
    int x3 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x3,y3,b);
    int y4 = 1+rand()%(BOARD_HEIGHT-2);
    int x4 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x4,y4,b);
}
void s_yellow(int x, int y, Board *b) {
    for(int i = 0; i < 10; i++) {
        int y1 = rand()%(BOARD_HEIGHT);
        int x1 = rand()%(BOARD_WIDTH);
        vanish(x1,y1,b);
    }
}
void b_yellow(int x, int y, Board *b) {
    for(int i = 0; i < 25; i++) {
        int y1 = rand()%(BOARD_HEIGHT);
        int x1 = rand()%(BOARD_WIDTH);
        vanish(x1,y1,b);
    }
}

void explosion(Board *b){
    for(int i = 0; i < BOARD_HEIGHT; i++){
        for(int j = 0; j < BOARD_WIDTH; j++){
            if(b.field[i][j] == '赫'){
                b.field[i][j] = space;
                b_red(j, i, b);
            }
            elseif(b.field[i][j] == '碧'){
                b.field[i][j] = space;
                b_greeeen(j, i, b);
            }
            elseif(b.field[i][j] == '琥'){
                b.field[i][j] = space;
                b_yellow(j, i, b);
            } 
            elseif(b.field[i][j] == '蒼'){
                b.field[i][j] = space;
                b_blue(j, i, b);
            }
            elseif(b.field[i][j] == 'れ'){
                b.field[i][j] = space;
                s_red(j, i, b);
            }
            elseif(b.field[i][j] == 'ぐ'){
                b.field[i][j] = space;
                s_greeeen(j, i, b);
            }
            elseif(b.field[i][j] == 'い'){
                b.field[i][j] = space;
                s_yellow(j, i, b);
            }
            elseif(b.field[i][j] == 'ぶ'){
                b.field[i][j] = space;
                s_blue(j, i, b);
            }
        }
    }
}

//
int countbomb(int x, int y, Board *b) {

}

//3つ以上は消し、4つ以上は爆弾にする処理
void change_bomb(Board *b, int x, int y, wchar_t color){ 
    //color:対象の色(赤青緑黄)
    //b[p.y][p.x]の色を赤 -> 'r' -> 'R'のように変化させる
    //'r'を探す -> その上下左右の'赤'を 'r' に変える(この時に最初の'r'を'R'に変える)
    //これを繰り返し、'r'が見つからなくなったら終了
    // -> scan_bomb で'R' をカウントする

    int num = wcschr(bubbles, color) - bubbles;
    wchar_t r = bubbles2[num];
    wchar_t R = bubbles3[num];
    int count = 1;

    int k=0;
    while(1) {
        if(color == bubbles[k]) break;
        k++;
    }
    b->field[y][x] = bubbles2[k];
    int flg = 1;
    while(flg == 1){
        //'r'を探す操作はしらみつぶしにする
        flg = 0;
        for(int i = 0; i < BOARD_HEIGHT - 1; i++){
            for(int j = 0; j < BOARD_WIDTH - 1; j++){
                if (b->field[i][j] == bubbles2[k]){
                    flg=1;
                    if(b->field[i][j - 1] == bubbles[k]){
                        b->field[i][j - 1] = bubbles2[k];
                        count++;
                    }
                    if(b->field[i][j + 1] == bubbles[k]){
                        b->field[i][j + 1] = bubbles2[k];
                        count++;
                    }
                    if(b->field[i - 1][j] == bubbles[k]){
                        b->field[i - 1][j] = bubbles2[k];
                        count++;
                    }
                    if(b->field[i + 1][j] == bubbles[k]){
                        b->field[i + 1][j] = bubbles2[k];
                        count++;
                    }
                    b->field[i][j] = bubbles3[k];
                }
            }
        }
    } 

    while(1){
        int flg = 0;//全フィールドの探査が終わって、countが3以上のものがなければwhileを抜ける。
        int count = 0;
        for (int i = 1; i < BOARD_WIDTH + 1; i++){
            for(int j = 1; j < BOARD_HEIGHT + 1; j++){
                for (int k = 0; k < 4; k++){
                    if(b->field[j][i] == bubbles[k]){
                        change_bomb(i, j, bubbles[k]);
                        count = scan_bomb();

                        //ここから、爆弾の用意をする。search_x, search_y はサーチ範囲を限定するもの
                        if(count >= 5){
                            b.field[j][i] = bigbomb[k]
                            for(int search_x = -1*count; search_x < count + 1; search_x++){
                                for (int search_y = -1*count, search_y = count + 1; search_y++){
                                    if(b.field[j + search_y][i + search_x] == babbles3[k]){
                                        b.field[j + search_y][i + search_x] = space;
                                        flg++
                                    }
                                }
                            } 
                        }

                        if(count == 4){
                            b.field[j][i] = smallbomb[k]
                            for(int search_x = -1*count; search_x < count + 1; search_x++){
                                for (int search_y = -1*count, search_y = count + 1; search_y++){
                                    if(b.field[j + search_y][i + search_x] == babbles3[c]){
                                        b.field[j + search_y][i + search_x] = space;
                                        flg++
                                    }
                                }
                            }
                        }

                        if(count == 3){
                            for(serch_x = -2; serch_x < 3; search_x++){
                                for(search_y = -1; search_y < 2; search_y++){
                                    if(b.field[j + search_y][i + search_x] == babbles3[c]){
                                        b.field[j + search_y][i + search_x] = space;
                                        flg++
                                    }
                                }
                            }
                        }
                        
                    }
                }
            }
        }
        if(flg == 0)break;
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
                //drop(b);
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
