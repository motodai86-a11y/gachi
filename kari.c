//爆弾処理
wchar babbles[] = L"赤緑黄青"
wchar babbles2[] = L"ｒｇｙｂ"
wchar babbles3[] = L"ＲＧＹＢ"
wchar bigbomb[] = L"赫碧金蒼"// 黄色の言い方は要議論
wchar smallbomb[] = L"れぐいぶ"//英語で呼んだ時の頭文字//要相談

void vanish(int x, int y, Board *b) {
    if((x>=0)&&(x<BOARD_WIDTH)&&(y>=0)&&(y<BOARD_HEIGHT)&&(b->field[x][y]!=bigbomb[0])&&(b->field[x][y]!=bigbomb[1])&&(b->field[x][y]!=bigbomb[2])&&(b->field[x][y]!=bigbomb[3])&&(b->field[x][y]!=smallbomb[0])&&(b->field[x][y]!=smallbomb[1])&&(b->field[x][y]!=smallbomb[2])&&(b->field[x][y]!=smallbomb[3])) {
        b->field[x][y] = space;
    }
}

void change_bomb(int x, int y, wchar color){ 
    // p:見つけたやつ　color:対象の色
    //この関数では、b[p.y][p.x]の色を
    //    赤 -> 'r' -> 'R' 
    //のように変化させる
    //'r'を探す -> その上下左右の'赤'を 'r' に変える(この時に最初の'r'を'R'に変える)
    //これを繰り返し、'r'が見つからなくなったら終了
    // -> scan_bomb で'R' をカウントする
    int rcount = 1;
    for(int k = 0; k < 4; k++){
        if (color == babbles[k]){
            b.field[y][x] = babbles2[k]
            rcount = 1
            while(rcount != 0){
                rcount = 0;
                //'r'を探す操作は申し訳ないけどしらみつぶしにする。伸びしろも必要
                for(int i = 1; i < BOARD_WIDTH + 1; i++){
                    for(int j = 1; j < BOARD_HEIGHT + 1; j++){
                        if (b.field[i][j] == babbles2[k]){
                            if(b.field[i - 1][j - 1] == babbles[k]){
                                b.field[i - 1][j - 1] = babbles2[k]
                            }
                            if(b.field[i - 1][j + 1] == babbles[k]){
                                b.field[i - 1][j + 1] = babbles2[k]
                            }
                            if(b.field[i + 1][j - 1] == babbles[k]){
                                b.field[i + 1][j - 1] = babbles2[k]
                            }
                            if(b.field[i + 1][j + 1] == babbles[k]){
                                b.field[i + 1][j + 1] = babbles2[k]
                            }
                            b.field[i][j] = babbles3[k]
                            rcount++;
                        }
                    }
                }
            } 
        }
    }
}

//'R','G','Y','B'が何個存在するか調べる
//change_bombの都度実行すれば色の入力は必要ない
int scan_bomb(){
    int count = 0;
    while(count == 0){
        for(int k = 0; k < 4; k++){
            for(int i = 1; i < BOARD_WIDTH + 1; i++){
                for(int j = 1; j < BOARD_HEIGHT + 1; j++){
                    if (b.field[i][j] = babbles3[k]){
                        count++;
                    } 
                }
            } 
        }
    }
    return count;
}

//mainの中に入れたっていい
//各色について爆弾を用意する。これが終われば、b.fieldには爆弾と、あと関係ないバブルだけが残っている。
while(1){
    int flg = 0//全フィールドの探査が終わって、countが3以上のものがなければwhileを抜ける。
    int count = 0;
    for (int a = 1; a < BOARD_WIDTH + 1; a++){
        for(int b = 1; b < BOARD_HEIGHT + 1; b++){
            for (int c = 0; c < 4; c++){
                if(b.field[b][a] == babbles[c]){
                    change_bomb(a, b, bables[c])
                    count = scan_bomb()

                    //ここから、爆弾の用意をする。search_x, search_y はサーチ範囲を限定するもの
                    if(count >= 5){
                        b.field[b][a] = bigbomb[c]
                        for(int search_x = -1*count; search_x < count + 1; search_x++){
                            for (int search_y = -1*count, search_y = count + 1; search_y++){
                                if(b.field[b + search_y][a + search_x] == babbles3[c]){
                                    b.field[b + search_y][a + search_x] = space;
                                    flg++
                                }
                            }
                        } 
                    }

                    if(count == 4){
                        b.field[b][a] = smallbomb[c]
                        for(int search_x = -1*count; search_x < count + 1; search_x++){
                            for (int search_y = -1*count, search_y = count + 1; search_y++){
                                if(b.field[b + search_y][a + search_x] == babbles3[c]){
                                    b.field[b + search_y][a + search_x] = space;
                                    flg++
                                }
                            }
                        }
                    }

                    if(count == 3){
                        for(serch_x = -2; serch_x < 3; search_x++){
                            for(search_y = -1; search_y < 2; search_y++){
                                if(b.field[b + search_y][a + search_x] == babbles3[c]){
                                    b.field[b + search_y][a + search_x] = space;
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
//ここまで爆弾の用意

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


void drop(void){
    ;
}
