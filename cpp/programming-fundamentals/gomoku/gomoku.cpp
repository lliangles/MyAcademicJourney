//本程式皆使用課堂內語法 
#include<iostream>//用於cin/cout 
#include<cstdlib>// 用於rand/srand
#include<iomanip>// 用於setw(寬度控制) 
#include<ctime>// 用於取出系統時間 
using namespace std;//標準命名空間，不需打std::cout等 
int main(){//主函式 

	srand(time(0));//設定亂數種子為當前系統時間(從1970/1/1累計到現在的格林威治標準時間秒數)，和課堂常用time(NULL)在c++而言是同一個概念 
	const int SIZE=15,empty='-',npc='X',pc='O'; //用const設為編譯時期常數，之後才能用SIZE宣告arr和brr 
	
	struct board{//我的第一個結構，存棋盤 
		char arr [SIZE][SIZE];//字元陣列(因為是要存o x - 
		char brr [SIZE][SIZE];//之後旋轉要用的佔存陣列 
	};
    board game; //宣告其型別為board的結構的變數game//之後可以用game.arr/game.brr 
    for (int i=0;i<SIZE; i++) {//跑列 
        for (int j=0;j<SIZE; j++) {//跑行 
            game.arr [i][j]= empty;//先把棋盤都塞滿empty(-)字元 
            game.brr [i][j]= empty;
        }
    }
    
    struct where{//第二個結構，存pc和mpc的落子點，利於每次勝負判斷時用 
		int y;//表示列座標 
		int x;//表示行座標 
	};
	where now={0,0};//宣告其型別where的結構的變數now
	//這裡是結構我覺得最好用的地方，因為他可以把(y,x)視為一個元素
	
	struct line{//第三個結構，存之後掃描的方向表示座標 
    int dy;//表示列座標
    int dx;//表示行座標 
    };
    //下面兩個都是一維陣列但一個元素都可以放(y,x)是多虧了他們都是行別為line的結構陣列 
    line four[4]={{0,1},{1,0},{1,-1},{1,1}};//右/下/左下/右下 
	line eight[8]={{-1,-1},{-1,0},{-1,1},{0,1},{1,1},{1,0},{1,-1},{0,-1}};//從左上角開始繞一圈 
    
    bool gameover= false;//遊戲一開始先設不能結束 
    int winner=0;//誰贏(1是玩家:2是電腦:3是平手棋盤滿)之後會用switch(winner)輸出誰贏 
    int when=0;//玩家和電腦的共同累積步數，從0開始所以之後判斷平手要記得減1 
    
	while(!gameover){//遊戲迴圈(不是gameover就繼續 
		
		if(when>=9 && when%10== 0) {//為了避免地0步就轉，所以才加入>=9這個條件(總之就是累積達十步觸發) 
            cout << "你正要下十的倍數步，棋盤要旋轉幾度?" <<endl;//提示 
            int a,angle;//宣告整數變數 
            cin >>a;//玩家輸入角度a 
	     
            while(a%90!=0){//如果不是90的倍數就只能一直輸入 
                cout<<"請輸入90的倍數"<<endl;//提示字 
                cin>>a;//再輸 
            }
        //接下來是課程有提過的旋轉方陣應用 
            angle =((a/90)%4+4)%4;//先算出總共要轉幾次
			//(a/90)算出有幾個90度，因為轉一圈等於沒轉所以我們可以直接%4，後面+4又整個%4是為了處理負數角度轉為正數 
    
            for(int w=0; w< angle ;w++){//剛殘算出來的要轉幾次 
                for(int i=0;i<SIZE;i++){//列 
                    for(int j=0;j<SIZE;j++){//行 
			            game.brr[j][SIZE-1-i] =game.arr[i][j];//上課提過的公式，先存到brr
                    }
                } 
                for(int i=0;i<SIZE;i++){
                    for(int j=0;j<SIZE;j++){
			            game.arr[i][j]=game.brr[i][j];//再把brr存到arr 整個過程會重複angle遍 
			        }
                }
	        } 
			
			cout<<"棋盤轉了"<<a<<"度"<<endl<<endl;//輸出璇傳角度 

        }
		cout<<"第"<<when<<"步"<<endl;//輸出上一次累積到現在是第幾步 
		cout<<"   ";//為了讓顯示行的索引值對齊 
		for(int a=0;a<SIZE; a++){cout<<setw(2)<<a<<" ";}//表示行的索引值(setw(2)是控制a永遠只有兩格寬) 
		cout<<endl;//換行(row) 
		for(int i=0;i<SIZE; i++){//列(表row) 
			cout<<setw(2)<<i<<" ";//表示列的索引值 
			for(int j=0;j<SIZE;j++){//行 
				cout<<" "<< game.arr [i][j]<<" ";//目前棋盤的每一格 
			}
			cout<<endl;//換行 
		}
		
		bool isPC= (when%2==0) ? true : false;//用三元運算式控制是玩家(PC)下棋嗎?=如過是累計偶數步?符合就是:不符合不是 
		
		if (isPC){//是玩家回合 
			
		    cout<<"輪到你，輸入座標(Y列X行):";//提示字 
		    while (true) {//while無限迴圈但內有break///但盡量不要用while(true)比較好 
                cin >>now.y>>now.x;//玩家輸入座標直接存入now，如果不符合再重新輸入 
                if (now.y>=0&&now.y<SIZE&&now.x>=0&&now.x<SIZE&& game.arr[now.y][now.x]==empty){//如果是在棋盤內而且又是空的 
                    game.arr[now.y][now.x]= pc;//讓玩家落子(pc在一開始有賦值為o 
                    break;//符合條件才能break 
                } else {//不符合時輸出提示字，依舊會進入下一輪 
                    cout <<"位置輸錯或該格已滿，請重新輸"<<endl; 
                }
            }
            
        }else{//如果不是pc落子就是npc(電腦)落子 
            cout <<"輪到電腦"<<endl;//提示字 
            bool space=false;//一開始宣告布林為沒找到落子空間 
            
            
            
			    for(int plan=1; plan<=4; plan++){//把前四個下棋順位塞在for迴圈這樣程式就會按照順位邏輯行動
				//為什麼只塞前四順位是因為前四順位都是固定從左上[0][0]開始找，沒有像plan5一樣用隨機起始點 
				//每個順位會有不一樣的行動邏輯(詳見規則)，但共通點都是先找到空格後判斷其空格周圍的情況 
                    char target = (plan==1||plan==4) ? npc : pc;//這是找的目標，一樣是用三元運算子 
                    bool Live3 = (plan==3||plan==4) ? true : false;//這是要不要做活三判斷，因為前兩順位是找4連下所以不用判斷活三 
                    for(int i=0;i<SIZE;i++){//列 
                    	if(space){//找到就要跳出避免繼續輪替到下一個思考順位 
                    		break;
						}
                        for(int j=0;j<SIZE;j++){//行 
                        	if(space){//同上 
                    		break; 
						    }
						    
                            if(game.arr[i][j]!=empty){//不是空格就繼續找 
				                continue;
			                }//是空格才會繼續進入下面的部分 
			                
			                //先計算連線數 
			                for (int d=0;d<4;d++){//輪替剛才前面宣告的一維方向陣列(要找的方向) 
			       	            int all=1;//總數一開始為一，是因為我把空格也算進去 
						        int p=0,n=0;//正面計數和反面計數 
						
		                        for(int k=1;k<5;k++){//只要從空格延伸出去四步就夠了因為是五子棋(之所以會從1開始是因為從0開始乘起來會是0) 
		                	        int cy= i + k*four[ d ].dy;//座標列=當前輪到的i +(是正方向所以是+)  延伸出去幾步*找的方向 
		                	        int cx= j + k*four[ d ].dx;//座標行=同上 
		                	        if(cy>=0&&cy<SIZE&&cx>=0&&cx<SIZE&& game.arr[cy][cx]==target){//如果延伸出去有在棋盤內且符合當前要者 
								        p++;//正方向累積子 
					     	        }else{
					     	    	    break;//不符合就跳出計數避免計算到非連續子，這很重要 
								    }
					     	    }
					            for(int k=1;k<5;k++){//同上述邏輯 
		                	        int cy= i - k*four[ d ].dy;//只是這裡是計算反方向所以用- 
		                	        int cx= j - k*four[ d ].dx;
		                	        if(cy>=0&&cy<SIZE&&cx>=0&&cx<SIZE&& game.arr[cy][cx]==target){
								       n++;//反方向累積子
					     	        }else{
					     	           break;//不符合就跳出
								    }
					     	    }
					     	
					     	    all+=p+n;//最後才加到總量(1(空格本身)+正+反 
					     	    
						     	if(!Live3){//不須判斷活三(前1、2順位 
								    if(all>=5){//這裡是指下在(1(空格本身)+正+反 )大於等於四以上連線(all包含空格) ，讓自己成為五(plan1)/擋住快成五(plan2)
									    game.arr[i][j]= npc;//落子 
					     		        now.y=i;  now.x=j;//存落子座標 
									    space=true;//找到了 
								    }
							    }else{
								    if(all==4){//這裡是指下在(1(空格本身)+正+反 )等於3(但還要判斷兩端)(all包含空格)，讓自己成為4(plan4)/擋住快成四(plan3)
									    int e1y= i + (p+ 1 )*four[ d ].dy;//利用剛才累加的正方向數+1
									    int e1x= j + (p+ 1 )*four[ d ].dx;
									    
									    int e2y= i - (n+ 1 )*four[ d ].dy;//利用剛才累加的反方向數+1
									    int e2x= j - (n+ 1 )*four[ d ].dx;
									    
								        bool e1open =(e1y>=0 && e1y<SIZE&& e1x>=0&&e1x<SIZE && game.arr[e1y][e1x]==empty);//得檢查正方向的外一格是否為空 
								        bool e2open =(e2y>=0 && e2y<SIZE&& e2x>=0&&e2x<SIZE && game.arr[e2y][e2x]==empty);//得檢查反方向的外一格是否為空 
									    if(e1open && e2open){//兩端都是空的才叫活三 
									       game.arr[i][j]= npc;//落子 
					     		           now.y=i;  now.x=j;//存 
					     		           space = true;//找到了 
									    }
								    }
							    }
					     	} 
					     		
				        }
				    }
                   
			    }
		
        	    if (!space){//如果前四順位都沒找到，才會進入順位五(下在任意旗子旁)
				//最遭情況一定會觸發順位五，因為我一開始就故意設計玩家先手所以一定找的到
				//plan5和前四順位不同，是隨機起始點遍歷全棋盤 
        		    int srrY=rand()% SIZE;//列偏移(隨機取0到SIZE-1) 
        		    int srrX=rand()% SIZE;//行偏移 
        		    for(int i=0;i<SIZE;i++){//列 
        		    	if(space){//找到就退出(前面已經解釋 
        		    		break;
						}
						for(int j=0;j<SIZE;j++){//行 
							if(space){//找到就退出 
								break;
							}
							
							int y=(i+srrY)%SIZE;//列)增量為1(i每次都+1)+固定偏移量%模數//據Hull-Dobell定理增量和模數互值所以它會遍歷全盤 
							int x=(j+srrX)%SIZE;//行)同上 
							if(game.arr[y][x]==empty){//如果找到空格 
							
							    for(int k=0;k<8;k++){//前面存的八方向繞空格一圈 
							
						            int ey =(y+ eight[k].dy);//繞的列 
						            int ex =(x+ eight[k].dx);//行 
						            if(ey>=0&&ey<SIZE&&ex>=0&&ex<SIZE&&game.arr[ey][ex]!=empty){//符合任意旗子(不是空的) 
						    	        game.arr[y][x]= npc;//落子 
						    	        now.y=y;//存落子點用於勝負判斷 
						                now.x=x;
						                space=true;//找到 
						                break;//跳出來不用再下 
						            }
						        }
							}
						}
					} 
        		    
			    }
			    
			    
			cout<<"電腦出手在"<<now.y<<"列"<<now.x<<"行"<<endl;//提示電腦落子點 
		}    
		
	    char a=game.arr[now.y][now.x];//直接令一個字元變數，從pc或者npc的落子點取出該格設為目標 
		
		for(int i=0;i<4;i++){//一樣是四方向延伸 
			int all=1;//要算到自己(目標) 
			for(int k=1;k<5;k++){//最多找+四步就夠 
				int y=now.y+ k* four[i].dy;//正方向延伸 
				int x=now.x+ k* four[i].dx;
				if(y>=0&&y<SIZE&&x>=0&&x<SIZE&&game.arr[y][x]==a){
					all++;//累加
				}else{break;}//之前忘記寫，會發生非連續子還累加的問題 
			}
			for(int k=1;k<5;k++){
				int y=now.y- k* four[i].dy;
				int x=now.x- k* four[i].dx;//反方向延伸 
				if(y>=0&&y<SIZE&&x>=0&&x<SIZE&&game.arr[y][x]==a){
					all++;//累加 
				}else{break;}
			}
			if(all>=5){//至少五連線就贏了，因為是五子棋 
				winner = (a==pc) ? 1:2;//看字元a是不是相等於pc的(o)是的話winner設為1，不是就2表示是電腦(npc)贏 
				gameover=true;//翻轉布林值就不會再繼續輪整個遊戲迴圈 
			}
			
		}
		
		if(!gameover && when ==SIZE*SIZE-1){//平手(累計步數達225-1就是滿盤，因為when是從0開始) 
			gameover=true;//遊戲結束 
			winner=3;//為了等等輸出勝負情況 
		}
		
    	when++;//如果沒人贏也沒平手，總步數++，並且繼續遊戲迴圈 
	
    }//遊戲迴圈尾端 
    
    switch(winner){//用switch-case輸出誰贏 
	 case 1:cout<<"\n"<<"玩家勝利";break;//一定要break不然會繼續輸出下面的 
	 case 2:cout<<"\n"<<"電腦勝利";break;
	 case 3:cout<<"\n"<<"棋盤已經滿了，平手";break;
    }
    cout<<"     結束了     在"<<"第"<<when<<"步"<<endl;//輸出結束總步數
	//之所以會需要再輸出一次棋盤，是因為我們每次都是在遊戲迴圈的一開始輸出棋盤的，勝負判斷後會直接跳出迴圈所以玩家會看不見勝負的棋盤
	//為什麼要在遊戲迴圈的一開始輸出棋盤，是因為我希望是累計達10步時的玩家下棋前要旋轉，這樣旋轉後就需要直接接著輸出棋盤的部分，否則玩家會看不到旋轉後的棋盤。 
    cout<<"   ";
		for(int a=0;a<SIZE; a++){cout<<setw(2)<<a<<" ";}
		cout<<endl;
		for(int i=0;i<SIZE; i++){
			cout<<setw(2)<<i<<" ";
			for(int j=0;j<SIZE;j++){
				cout<<" "<< game.arr [i][j]<<" ";
			}
			cout<<endl;
		}
    

return 0;//結束程式 
}
