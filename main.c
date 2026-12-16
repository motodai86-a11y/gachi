#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>  //Sleep関数
//日本語文字列を扱う際必要
#include <wchar.h>
#include <locale.h>
#define BOARD_WIDTH 7  //横
#define BOARD_HEIGHT 12  //縦
wchar_t space = L'＿';  //背景(何もなし)
wchar_t space2 = L'・';  //消えたときのエフェクト
wchar_t wall = L'ー';
wchar_t bubbles[] = L"赤緑黄青";
wchar_t bubbles2[] = L"ｒｇｙｂ";
wchar_t bubbles3[] = L"ＲＧＹＢ";
wchar_t bigbomb[] = L"赫碧琥蒼";// 黄色の言い方は要議論
wchar_t smallbomb[] = L"れぐいぶ";//英語で呼んだ時の頭文字
int variety = 4;  //色の数

int score;
int turn = 0;  //せり上がるまでのカウント
int level = 1;  //レベル(1~5、カウントは5-level+1)
int wait = 300000; //画面遷移時間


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
    //表示関連
    system("clear");
    printf("\x1b[100m    \x1b[1mBaBBle\x1b[0m\x1b[100m \x1b[1;31mB\x1b[32mo\x1b[33mm\x1b[34mB   \x1b[0m\r\n");
    printf("\x1b[100m   \x1b[1mScore:\x1b[0;100m %05d   \x1b[0m\r\n", score);
    printf("\x1b[100m     \x1b[1mLevel:\x1b[0;100m %d     \x1b[0m\r\n", level);
    printf("\x1b[100m     \x1b[1mTurn:\x1b[0;100m %02d     \x1b[0m\r\n", turn);

    if(p.x!=-1) b.field[p.y][p.x] = bubble;
    //上の枠表示
    /**for(int i=0; i<BOARD_WIDTH+1; i++) {
        printf("\x1b[90;100m%lc\x1b[0m", wall);
    }
    printf("\x1b[90;100m%lc\x1b[0m\r\n", wall);*/
    for(int i = 0; i < BOARD_HEIGHT; ++i) {
        //左の枠表示
        printf("\x1b[90;100m%lc\x1b[0m", wall);
        for(int j=0; j<BOARD_WIDTH; j++) {
            if(b.field[i][j]==space) {
                printf("\x1b[30m%lc\x1b[0m", space);
            } else if(b.field[i][j]==space2) {
                printf("\x1b[37m%lc\x1b[0m", space2);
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
        b->field[y][x] = space2;
        score += 50;//*(level/2+1);
    }
}

//3X3bomb
void s_red(int x, int y, Board *b) {
    for(int i = x - 1; i <= x + 1; i++) {
        for(int j = y - 1; j <= y + 1; j++) {
            vanish(i, j, b);
        }
    }
}
//5X5bomb
void b_red(int x, int y, Board *b) {
    for(int i = x - 2; i <= x + 2; i++) {
        for(int j = y - 2; j <= y + 2; j++) {
            vanish(i, j, b);
        }
    }
}
//yoko
void s_greeeen(int x, int y, Board *b) {
    for(int i = 0; i < BOARD_WIDTH; i++) {
        vanish(i, y, b);
    }
}
//tateyoko
void b_greeeen(int x, int y, Board *b) {
    for(int i = 0; i < BOARD_WIDTH; i++) {
        vanish(i, y, b);
    }
    for(int i = 0; i < BOARD_HEIGHT; i++) {
        vanish(x, i, b);
    }
}
//blue用の補助関数
void sub_blue(int x, int y, Board *b) {
    vanish(x,y,b);
    vanish(x-1,y,b);
    vanish(x+1,y,b);
    vanish(x,y-1,b);
    vanish(x,y+1,b);
}
//十字2
void s_blue(int x, int y, Board *b) {
    int y1 = 1+rand()%(BOARD_HEIGHT-2);
    int x1 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x1,y1,b);
    int y2 = 1+rand()%(BOARD_HEIGHT-2);
    int x2 = 1+rand()%(BOARD_WIDTH-2);
    sub_blue(x2,y2,b);
}
//十字4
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
//random10
void s_yellow(int x, int y, Board *b) {
    for(int i = 0; i < 10; i++) {
        int y1 = rand()%(BOARD_HEIGHT);
        int x1 = rand()%(BOARD_WIDTH);
        vanish(x1,y1,b);
    }
}
//random25
void b_yellow(int x, int y, Board *b) {
    for(int i = 0; i < 25; i++) {
        int y1 = rand()%(BOARD_HEIGHT);
        int x1 = rand()%(BOARD_WIDTH);
        vanish(x1,y1,b);
    }
}
//爆破
void explosion(Board *b){
    int flg = 1;
    while(flg) {
        flg=0;
        for(int i = 1; i < BOARD_HEIGHT; i++){
            for(int j = 0; j < BOARD_WIDTH; j++){
                if(b->field[i][j] == bigbomb[0]){
                    flg=1;
                    b->field[i][j] = space;
                    b_red(j, i, b);
                }
                else if(b->field[i][j] == bigbomb[1]){
                    flg=1;
                    b->field[i][j] = space;
                    b_greeeen(j, i, b);
                }
                else if(b->field[i][j] == bigbomb[2]){
                    flg=1;
                    b->field[i][j] = space;
                    b_yellow(j, i, b);
                } 
                else if(b->field[i][j] == bigbomb[3]){
                    flg=1;
                    b->field[i][j] = space;
                    b_blue(j, i, b);
                }
                else if(b->field[i][j] == smallbomb[0]){
                    flg=1;
                    b->field[i][j] = space;
                    s_red(j, i, b);
                }
                else if(b->field[i][j] == smallbomb[1]){
                    flg=1;
                    b->field[i][j] = space;
                    s_greeeen(j, i, b);
                }
                else if(b->field[i][j] == smallbomb[2]){
                    flg=1;
                    b->field[i][j] = space;
                    s_yellow(j, i, b);
                }
                else if(b->field[i][j] == smallbomb[3]){
                    flg=1;
                    b->field[i][j] = space;
                    s_blue(j, i, b);
                }
                else if(b->field[i][j] == space2) {
                    b->field[i][j] = space;
                }
            }
        }
        if(flg==1) {
            Point p = {.x = -1, .y = 0};
            displayfield(*b, p, bubbles[0]);
            usleep(wait);
        }
    }
}

//3つ以上は消し、4つ以上は爆弾にする処理
int change_bomb(Board *b, int x, int y, wchar_t color){ 
    //color:対象の色(赤青緑黄)
    //b[p.y][p.x]の色を赤 -> 'r' -> 'R'のように変化させる
    //'r'を探す -> その上下左右の'赤'を 'r' に変える(この時に最初の'r'を'R'に変える)
    //これを繰り返し、'r'が見つからなくなったら終了
    // -> scan_bomb で'R' をカウントする
    int k=-1;
    for(int i=0;i<4;i++) {
        if(color == bubbles[i]) {
            k=i;
            break;
        }
    }
    if(k==-1) return 0;
    wchar_t r = bubbles2[k];
    wchar_t R = bubbles3[k];
    int count = 1;
    b->field[y][x] = r;
    int flg = 1;
    while(flg == 1){
        //'r'を探す操作はしらみつぶしにする
        flg = 0;
        for(int i = 1; i < BOARD_HEIGHT; i++){
            for(int j = 0; j < BOARD_WIDTH; j++){
                if (b->field[i][j] == r){
                    flg=1;
                    if(b->field[i][j - 1] == color){
                        b->field[i][j - 1] = r;
                        count++;
                    }
                    if(b->field[i][j + 1] == color){
                        b->field[i][j + 1] = r;
                        count++;
                    }
                    if(b->field[i - 1][j] == color){
                        b->field[i - 1][j] = r;
                        count++;
                    }
                    if(b->field[i + 1][j] == color){
                        b->field[i + 1][j] = r;
                        count++;
                    }
                    b->field[i][j] = R;
                }
            }
        }
    }
    //ここから、爆弾の用意をする。search_x, search_y はサーチ範囲を限定するもの
    //大爆弾
    if(count >= 5){
        score += 100*(level/2+1)*count;
        for(int search_x = -1*count+1; search_x <= count; search_x++){
            for (int search_y = -1*count+1; search_y <= count; search_y++){
                if(b->field[y + search_y][x + search_x] == R){
                    b->field[y + search_y][x + search_x] = space2;
                }
            }
        }
        b->field[y][x] = bigbomb[k];
        Point p = {.x = -1, .y = 0};
        displayfield(*b, p, color);
        usleep(wait);
        return 2;
    } else if(count == 4) {
        score += 50*(level/2+1)*count;
        for(int search_x = -3; search_x <= 3; search_x++){
            for (int search_y = -3; search_y <= 3; search_y++){
                if(b->field[y + search_y][x + search_x] == R){
                    b->field[y + search_y][x + search_x] = space2;
                }
            }
        }
        b->field[y][x] = smallbomb[k];
        Point p = {.x = -1, .y = 0};
        displayfield(*b, p, color);
        usleep(wait);
        return 2;
    } else if(count == 3){
        score += 50*(level/2+1)*count;
        for(int search_x = -2; search_x <= 2; search_x++){
            for(int search_y = -2; search_y <= 2; search_y++){
                if(b->field[y + search_y][x + search_x] == R){
                    b->field[y + search_y][x + search_x] = space2;
                }
            }
        }
        Point p = {.x = -1, .y = 0};
        displayfield(*b, p, color);
        usleep(wait);
        return 1;
    } else {
        for(int search_x = -1; search_x <= 1; search_x++){
            for(int search_y = -1; search_y <= 1; search_y++){
                if(b->field[y + search_y][x + search_x] == R){
                    b->field[y + search_y][x + search_x] = color;
                }
            }
        }
        return 0;
    }
}

//落とす処理
void drop(Board *b, Point p, wchar_t bubble){
    // 左の列から順番に処理する
    for(int x = 0; x < BOARD_WIDTH; x++) {

        // 次にバブルを置く位置を最下段に設定
        int dest = BOARD_HEIGHT - 1;

        // 下から上に探索する
        for(int y = BOARD_HEIGHT - 1; y >= 1; y--) {

            // バブルが存在する場合
            if(b->field[y][x] != space && b->field[y][x] != space2) {

                // バブルを下にコピーする
                b->field[dest][x] = b->field[y][x];

                // 次に置く位置を1つ上げる
                dest--;
            }
        }

        // コピー後に残った不要なバブルを消す
        while(dest >= 1) {
            b->field[dest][x] = space;
            dest--;
        }
    }
    Point p1 = {.x=-1,.y=0};
    displayfield(*b, p1, bubble);
    usleep(wait);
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
    int anim = 0; //anim=0のときのみキー入力を受け付ける
    score=0;

    system("/bin/stty raw onlcr");  //enterを押さなくてもキー入力を受け付ける
    setlocale(LC_ALL, "");  //なんかおまじない

    while(1) {        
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
                if((turn%10)==0 && level < 5) {
                    level++;
                }
                //落としたことで3つ揃ったら消す
                int flg=change_bomb(&b, p.x, tmp, bubble);
                while(flg>0) {
                    if(flg==2) {
                        Point p1 = {.x=-1,.y=0};
                        displayfield(b, p1, bubble);
                        usleep(wait);
                        explosion(&b);
                    }
                    drop(&b,p,bubble);
                    flg=0;
                    for(int i=1;i<BOARD_HEIGHT;i++) {
                        for(int j=0;j<BOARD_WIDTH;j++) {
                            //printf("%lc",b.field[i][j]);
                            if(b.field[i][j]!=space) {
                                int a = change_bomb(&b,j,i,b.field[i][j]);
                                if(flg<a) {
                                    flg=a;
                                    score += 100;
                                }
                            }
                        }
                    }
                }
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

        //デバッグ用
        /**
        for(int i=0;i<BOARD_HEIGHT;i++) {
            for(int j=0;j<BOARD_WIDTH;j++) {
                printf("%lc",b.field[i][j]);
            }
            printf("\n");
        }*/

        if ((c = getchar()) == '.') { // '.' を押すと抜ける
            break;
        }
    }

    system("/bin/stty cooked");  // 後始末

    return 0;
}
