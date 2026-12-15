//爆弾処理
wchar babbles[] = L"赤緑黄青"
wchar babbles2[] = L"ｒｇｙｂ"
wchar babbles3[] = L"ＲＧＹＢ"
setlocale(LC_ALL, ""); //towupperに必要？なおまじない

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
    int count = 0
    while(count == 0){
        for(int k = 0; k < 4; k++){
            for(int i = 1; i < BOARD_WIDTH + 1; i++){
                for(int j = 1; j < BOARD_HEIGHT + 1; j++){
                    if (b.field[i][j] = babbles2[k]){
                        count++;
                    } 
                }
            } 
        }
    }
    return count;
}

void create_bomb(int x, int y, wchar color){
    
}


void explosion(wchar){
    //爆弾文字　－＞　'＿'
    
}

void drop(void){
    ;
}

while(1){
    int flag = 1;
    for{i;i<BOARDsize)  //もう変化しない時に
        for{j
            wchar origin_color=b.field[i][j]
            change_bomb(i,j,b.field[i][j]);
            count = scan_bomb(b);
            flag *= count<3;
            if(count >= 5){
                b.field[i][j] = 'O';
                for(int k){
                    for(l){
                        if(w)
                        b.field[k][l] = space;
                    }
                }
            if(4){
                if(origin_color);
                b.field[i][j]=r_bomb~y_bomb
                space
            }
            if(3){
                space
            }
        }
    }

    for(i){
        for(j){
            explosion(b.field[i][j]);
        }
    }
    otosukansuu;
    if flag=1{
        break;
    }
}