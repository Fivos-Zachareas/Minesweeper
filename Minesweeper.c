/*
Fivos Zachareas
AM:2022202100057
dit21057@go.uop.gr

Irini Lentzaki
AM:2022202100105
dit21105@go.uop.gr
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
char **board_Hidden=NULL;//global krimmenos pinakas board
char **board_Visible=NULL;//global emfanisimos ston xristi pinakas board2
int board_size1=0;//global grammes tou pinaka board
int board_size2=0;// global stiles tou pinaka board


int FILL_PERCENTGLOB=0;// global apothikeusi to gemisma pinaka me papakia tis ekato 
int rows_Hidden=0;//grammes tou krimmenou pinaka board
int cowls_Hidden=0;//stiles tou krimmenou pinaka board
int rows_Visible=0;//grammes tou emfanisimou pinaka board2
int cowls_Visible=0;//stiles tou emfanisimou pinaka board2
int count_p=0;
int count_m=0;
int count_unm=0;
int count_c=0;
int count_anadrglob=0;
int koutia_anoigmena=0;
int count_gia_epomeni_pista=0;
int num_fillglob=0;
int count_boardnpista=0;
int count_global=0;
/*SINARTISIS*/
int open(int x,int y);/*Anigi to koutaki*/ 
int mark(int x ,int y);/*Markari to koutaki pou ipotithete exi narki*/
int unmark(int x,int y);/*Ksemarkari ta markarismena koutakia gia na sinexisi to paixnidi*/
int cheat(int x,int y);/*Boithai ton xristi gia to tetragonaki pou antistixi stis sidetagmenes*/
void exit_function();

int main() {
    char difficulty;//perniena xaraktira kai me basi auto epilegi tin diskolia
    int BOARD_SIZE1,BOARD_SIZE2,FILL_PERCENT;//grammes,stiles,to tis ekato gemisma @

    int i,j,elenktis,count = 0;//GIA TIS BOMBES
    int x,y,ch,count1,count2,count3;
    
    // Initialize the random number generator
    srand(time(NULL));

    do{
    printf("enter x dimension of board for  4<BOARD_SIZE1<31 : ");//checks if board size is within limits
    scanf("%d",&BOARD_SIZE1);
    if(BOARD_SIZE1 < 5 || BOARD_SIZE1 > 30){//apoto 5 kai pano gia na exi dio ebodia kai na min termatizi kateuthian
      printf("invalid board size\n\n");
    }
    }while(BOARD_SIZE1 < 5 || BOARD_SIZE1 > 30);

    do{
    printf("enter y dimension of board 3<BOARD_SIZE2<31: ");//checks if board size is within limits
    scanf("%d",&BOARD_SIZE2);
    if(BOARD_SIZE2 < 4 || BOARD_SIZE2 > 30){
      printf("invalid board size\n\n");
    }
    }while(BOARD_SIZE2 < 4 || BOARD_SIZE2 > 30);
    
    do{
      printf("select game difficulty ");
      printf("easy (e), medium (m), hard (h), impossible (i):");

    }while(getchar() != '\n');

      difficulty = getchar();
      printf("\n");
    do{
      if(difficulty != 'e' && difficulty != 'm' && difficulty != 'h' && difficulty!='i'){
        printf("invalid game difficulty\n\n");
        printf("Doste ksana bathmo diskolias e gia to eukolo/m gia to metrio/h gia to diskolo/i gia to impossibol:");
        difficulty = getchar();
      }
    }while(difficulty != 'e' && difficulty != 'm' && difficulty != 'h' && difficulty!='i');

    if(difficulty == 'e'){
      FILL_PERCENT= 10;

    }else if(difficulty == 'm'){ 
      FILL_PERCENT = 15;
    
    }else if(difficulty == 'h'){
      FILL_PERCENT = 20;
     
    }else if(difficulty == 'i'){
        FILL_PERCENT= 25;
    }
    else{
      printf("invalid input\n");
    }

    FILL_PERCENTGLOB=FILL_PERCENT;//bazoume se gloabl metabliti to fill percent

    char  **board=(char**)malloc(BOARD_SIZE1*sizeof(char*));
        if(board == NULL){
          printf("No memory available\n");
          exit(1);
        }
      for(i=0;i<BOARD_SIZE1;i++){
          board[i]=(char *)malloc(BOARD_SIZE2*sizeof(char));
          if(board[i]==NULL){
              printf("no memory available\n");
              exit(1);
            }
      }
      board_Hidden=board;//bazoume se global metabliti ton board

      board_size1=BOARD_SIZE1;//bazoume se global metabliti tis grammes tou pinaka

      board_size2=BOARD_SIZE2;//bazoume se global metabliti tis stiles tou pinaka

      int rows_Hidden=0;
      int cowls_Hidden=0;
      


   int  num_fill = BOARD_SIZE1 * BOARD_SIZE2 * FILL_PERCENT / 100;
    
    
//printf("%d",num_fill);
     // printf("\n\n");
    // Fill the board with '.'
    for (i = 0; i < BOARD_SIZE1; i++) {
        for (j = 0; j < BOARD_SIZE2; j++) {
            board[i][j] = '.';
            count_gia_epomeni_pista++;//global metabliti pou metrai tis thesis tou pinaka
        }
    }
     // printf("%d\n",count_gia_epomeni_pista);
    // Fill % of the board with '@'
    while (count < num_fill) {
        i = rand() % BOARD_SIZE1;
        j = rand() % BOARD_SIZE2;
        if (board[i][j] == '.') {
            board[i][j] = '@';
            count++;
            count_global++;
        }
          
    } 
  
    count_boardnpista=count_gia_epomeni_pista;//bazoume se global metabliti to count gia epomeni pista ta koutakia xoris bombes

    count_gia_epomeni_pista=count_gia_epomeni_pista-num_fill;//kai edo aferoume tin global metaliti count_gia_epomeni_pista gia na isoute me ta koutakia pou apomenoun xoris tis bombes
    
    //printf("%d\n",count_gia_epomeni_pista);
        int k=1;
         printf("   ");
         for(j=1;j<BOARD_SIZE2+1;j++){
        
           printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<BOARD_SIZE2*2+4;j++){
           printf("-");
        }
        printf("\n");
                printf("%2d|",k);
             for(i=0;i<BOARD_SIZE1;i++){   
              for(j=0;j<BOARD_SIZE2;j++){
                 printf(" %c",board[i][j]);
               
                }
                printf("\n");  
                ++k;
                if(k<=BOARD_SIZE1)
                printf("%2d|",k);
                
                
             }

            /*DIMIOURGIA ARITHMON GIRO APO TA EBODIA*/
            for(i=0;i<BOARD_SIZE1;i++){
              for(j=0;j<BOARD_SIZE2;j++){
                if(board[i][j]=='@'){             
                    for(x=i-1;x<=i+1;x++){
                      for(y=j-1;y<=j+1;y++){
                        if(x>=0 && x<BOARD_SIZE1 && y>=0 && y<BOARD_SIZE2){
                          if(board[x][y]=='7')
                          board[x][y]='7'+1;
                          if(board[x][y]=='6')
                          board[x][y]='6'+1;
                          if(board[x][y]=='5')
                          board[x][y]='5'+1;
                          if(board[x][y]=='4')
                          board[x][y]='4'+1;
                          if(board[x][y]=='3')
                          board[x][y]='3'+1;
                          if(board[x][y]=='2')
                          board[x][y]='2'+1;
                          if(board[x][y]=='1')
                          board[x][y]='1'+1;
                          if(board[x][y]=='.'){
                            board[x][y]='1';
                          }
                          
                        }
                      }
                    }
                }
                
              }
              
            }

        k=1;
        printf("   ");
         for(j=1;j<BOARD_SIZE2+1;j++){
          printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<BOARD_SIZE2*2+4;j++){
          printf("-");
        }
        printf("\n");
            printf("%2d|",k);
            for(i=0;i<BOARD_SIZE1;i++){   
            for(j=0;j<BOARD_SIZE2;j++){
                 printf(" %c",board[i][j]);
                }
                printf("\n");  
                ++k;
              if(k<=BOARD_SIZE1)
                printf("%2d|",k);  
             }
             k=0;
            printf("\n\n");


           
           
            char  **board2=(char**)malloc(BOARD_SIZE1*sizeof(char*));
                if(board2 == NULL){
                  printf("No memory available\n");
                  exit(1);
                }
              for(i=0;i<BOARD_SIZE1;i++){
                  board2[i]=(char *)malloc(BOARD_SIZE2*sizeof(char));
                  if(board2[i]==NULL){
                      printf("no memory available\n");
                      exit(1);
                    }
              }

            board_Visible=board2;

            for(i=0;i<BOARD_SIZE1;i++){   
              for(j=0;j<BOARD_SIZE2;j++){
                  board2[i][j]='#';
                }
            }
            int rows_Visible=BOARD_SIZE1;
            int cowls_Visible=BOARD_SIZE2;

         k=1;
        printf("   ");
         for(j=1;j<BOARD_SIZE2+1;j++){
          printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<BOARD_SIZE2*2+4;j++){
          printf("-");
        }
        printf("\n");
            printf("%2d|",k);
            for(i=0;i<BOARD_SIZE1;i++){   
            for(j=0;j<BOARD_SIZE2;j++){
                 printf(" %c",board2[i][j]);
                }
                printf("\n");  
                ++k;
              if(k<=BOARD_SIZE1)
                printf("%2d|",k);  
             }
             k=0;
            printf("\n\n");









            int count_papaki=0;//metritis gia tin proti fora pou o xristis tha petixi @
            int count_mark=0;//metritis gia tis eukerires pou tha exi o xristis gia na markari
            int count_cheat=0;//metritis gia tis eukeries pou tha exi o xristis gia na di ti kribete apo kato
            int count_unmark=0;//metritis gia tis eukairies pou tha exi na dosi o xristis gia na ksemarkari kapio markarismeno koutaki
            //printf("%d/n",count_gia_epomeni_pista);
               while(1){
                      
                    
                  printf("Doste 0 ean thelete na aniksete kapio koutaki/Gia na markarete patiste to 1//Gia na mathete ti kribete apo kato apo ena koutaki 2//Gia na ksemarkarete to koutaki patiste to 3//Giana bgite to 4");
                  scanf("%d",&ch);
                    if(ch==0){
                      count_p=count_papaki;
                       count_papaki++;
                      open(x,y);
                   
                    }
                     
                    if(ch==1){
                      count_m=count_mark;
                      count_mark++;
                      mark(x,y);
                      printf("EXETE AKOMA %d\n",3-count_m);
                    
                    }
              
              


                    if(ch==2){
                    count_c=count_cheat;
                    count_cheat++;
                    cheat(x,y);
                    printf("EXETE AKOMA %d\n",2-count_c);
                    }
                    
                   

                    //bonus
                    if(ch==3){
                    count_unm=count_unmark;
                    count_unmark++;
                    unmark(x,y);
                    }
                     if(ch==4){
                        exit_function();
                     
                    }
                    
                
                  
                  //epomeni pista ean oloklirothi i proigoumeni
                 if(count_gia_epomeni_pista==count)
                 break;  
                  printf("\n\n");

               }
                 while(count_gia_epomeni_pista==count){
                  
                   
                    int i=0,j=0;
                  count_gia_epomeni_pista=0;
                  int  old_board_size1=BOARD_SIZE1;
                  
                    BOARD_SIZE1+=5;
                    BOARD_SIZE2+=5;
                     if((BOARD_SIZE1>30)||(BOARD_SIZE2>30))
                      exit_function();
                       printf("Ta kataferes!");
                    printf("NEA PISTA");

                    board_size1=BOARD_SIZE1;
                      count=0;
                      board_size2=BOARD_SIZE2;
                      int rows_Hidden=0;
                      int cowls_Hidden=0;

              board=(char**)realloc(board,BOARD_SIZE1*sizeof(char*));
             for(i=0;i<BOARD_SIZE1;i++){
              if(i<old_board_size1)
              board[i]=realloc(board[i],BOARD_SIZE2*sizeof(char));
              else
              board[i]=malloc(BOARD_SIZE2*sizeof(char));
             }
                  
                board_Hidden=board;
                count_global=0;

              num_fill = BOARD_SIZE1 * BOARD_SIZE2 * FILL_PERCENTGLOB / 100;



                printf("\n\n");
              // Fill the board with '.'
              for (i = 0; i < BOARD_SIZE1; i++) {
                  for (j = 0; j < BOARD_SIZE2; j++) {
                      board[i][j] = '.';
                      count_gia_epomeni_pista++;
                  }
              }

              // Fill % of the board with '@'
              while (count < num_fill) {
                  i = rand() % BOARD_SIZE1;
                  j = rand() % BOARD_SIZE2;
                  if (board[i][j] == '.') {
                      board[i][j] = '@';
                      count_global++;
                      count++;
                  }
              } 
              count_global=count;
               count_boardnpista=count_gia_epomeni_pista;
              count_gia_epomeni_pista=count_gia_epomeni_pista-num_fill;
                  int k=1;
                  printf("   ");
                  for(j=1;j<BOARD_SIZE2+1;j++){
                  
                    printf("%2d",j);
                  }
                  printf("\n");
                  for(j=1;j<BOARD_SIZE2*2+4;j++){
                    printf("-");
                  }
                  printf("\n");
                          printf("%2d|",k);
                      for(i=0;i<BOARD_SIZE1;i++){   
                        for(j=0;j<BOARD_SIZE2;j++){
                          printf(" %c",board[i][j]);
                        
                          }
                          printf("\n");  
                          ++k;
                          if(k<=BOARD_SIZE1)
                          printf("%2d|",k);
                          
                          
                      }
                      /*DIMIOURGIA ARITHMON GIRO APO TA EBODIA*/
                      for(i=0;i<BOARD_SIZE1;i++){
                        for(j=0;j<BOARD_SIZE2;j++){
                          if(board[i][j]=='@'){             
                              for(x=i-1;x<=i+1;x++){
                                for(y=j-1;y<=j+1;y++){
                                  if((x>=0 && x< BOARD_SIZE1) && (y>=0 && y<BOARD_SIZE2)){
                                    if(board[x][y]=='7')
                                    board[x][y]='7'+1;
                                    if(board[x][y]=='6')
                                    board[x][y]='6'+1;
                                    if(board[x][y]=='5')
                                    board[x][y]='5'+1;
                                    if(board[x][y]=='4')
                                    board[x][y]='4'+1;
                                    if(board[x][y]=='3')
                                    board[x][y]='3'+1;
                                    if(board[x][y]=='2')
                                    board[x][y]='2'+1;
                                    if(board[x][y]=='1')
                                    board[x][y]='1'+1;
                                    if(board[x][y]=='.'){
                                      board[x][y]='1';
                                    }
                                    
                                  }
                                }
                              }
                          }
                          
                        }
                        
                      }

                  k=1;
                  printf("   ");
                  for(j=1;j<BOARD_SIZE2+1;j++){
                    printf("%2d",j);
                  }
                  printf("\n");
                  for(j=1;j<BOARD_SIZE2*2+3+1;j++){
                    printf("-");
                  }
                  printf("\n");
                      printf("%2d|",k);
                      for(i=0;i<BOARD_SIZE1;i++){   
                      for(j=0;j<BOARD_SIZE2;j++){
                          printf(" %c",board[i][j]);
                          }
                          printf("\n");  
                          ++k;
                        if(k<=board_size1)
                          printf("%2d|",k);  
                      }
                      k=0;
                      printf("\n\n");
                       

             board2=(char**)realloc(board2,BOARD_SIZE1*sizeof(char*));
             for(i=0;i<BOARD_SIZE1;i++){
              if(i<old_board_size1)
              board2[i]=realloc(board2[i],BOARD_SIZE2*sizeof(char));
              else
              board2[i]=malloc(BOARD_SIZE2*sizeof(char));
             }

              

            for(i=0;i<BOARD_SIZE1;i++){   
              for(j=0;j<BOARD_SIZE2;j++){
                  board2[i][j]='#';
                }
            }
              board_Visible=board2;

            int rows_Visible=BOARD_SIZE1;
            int cowls_Visible=BOARD_SIZE2;

            k=1;
        printf("   ");
         for(j=1;j<BOARD_SIZE2+1;j++){
          printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<BOARD_SIZE2*2+4;j++){
          printf("-");
        }
        printf("\n");
            printf("%2d|",k);
            for(i=0;i<BOARD_SIZE1;i++){   
            for(j=0;j<BOARD_SIZE2;j++){
                 printf(" %c",board2[i][j]);
                }
                printf("\n");  
                ++k;
              if(k<=BOARD_SIZE1)
                printf("%2d|",k);  
             }
             k=0;
            printf("\n\n");


            int count_papaki=0;
            int count_mark=0;
            int count_cheat=0;
            int count_unmark=0;
           
               while(1){
                      
                    
                  printf("Doste 0 ean thelete na aniksete kapio koutaki/Gia na markarete patiste to 1/Gia na mathete ti kribete apo kato apo ena koutaki 2,Gia na ksemarkarete to koutaki patiste to 3,Giana bgite to 4");
                  scanf("%d",&ch);
                    if(ch==0){
                      count_p=count_papaki;//bazi se global metabliti 
                      count_papaki++;
                      open(x,y);
                    }
                      
                    if(ch==1){
                      count_m=count_mark;
                      count_mark++;
                      mark(x,y);
                      printf("EXETE AKOMA %d\n",3-count_m);
                    
                    }
              
              


                    if(ch==2){
                    count_c=count_cheat;
                    count_cheat++;
                    cheat(x,y);
                    printf("EXETE AKOMA %d\n",2-count_c);
                    }
                   

                    //bonus
                   if(ch==3){
                    count_unm=count_unmark;
                    count_unmark++;
                    unmark(x,y);
                    }

                  if(ch==4){
                        exit_function();
                     
                    }

                  if(count_gia_epomeni_pista==count){
                  printf("Bravo nikises.Pas se epomeni pista");
                 break;
                  }
                
               
              
                    }
                 
               
               }
                   

                    
                  printf("\n\n");
               

     
      printf("GAME ENDED\n");
      for(i=0;i<BOARD_SIZE1;i++){
        free(board[i]);
      }
      free(board);
    printf("\n");

    for(i=0;i<BOARD_SIZE1;i++){
        free(board2[i]);
      }
      free(board2);
    printf("\n");
  return 0;
}





    int openrecursive(int x,int y){
       int i,j;
                          
                            //elenxi egiri timi
                        if(((x<0) || (x>board_size1-1)) || ((y<0) || (y>board_size2-1))){
                                return 0;
                                
                              }

                        if(board_Visible[x][y]!='#')
                          return 0;
                  
                    
                    

                        if(board_Hidden[x][y]=='@'){
                         
                          return 1;
                        }

                       board_Visible[x][y]=board_Hidden[x][y]; 
                       
                      if((board_Hidden[x][y]>='1')&&(board_Hidden[x][y]<='8')){
                        return 0;
                      }
                   

                    for(i=x-1;i<=x+1;i++){
                      for(j=y-1;j<=y+1;j++){
                      
                        
             
                          if (openrecursive(i,j) == 1){
                             return 1;
                             }
                        

                      }
                    }


                  return 0;
    }

int open(int x,int y){
int i,j,k;
count_gia_epomeni_pista=count_boardnpista;
count_gia_epomeni_pista=count_gia_epomeni_pista- num_fillglob;
 
          printf("\n");  
              printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y:\n");
              scanf("%d",&x);
              scanf("%d",&y);
              x=x-1;
              y=y-1;
              //elenxi egiri timi
                while((x<0 || x>board_size1)&&(y<0 || y>board_size2)){
                printf("Doste egkiri timi grammis kai stilis me basi ton pinaka:");
                    scanf("%d",&x);
                    scanf("%d",&y);
                    x=x-1;
                    y=y-1;
                }
                    
                   while(board_Visible[x][y]!='#'){
                          printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y to opio den exi anixti:\n");
                          scanf("%d",&x);
                          scanf("%d",&y);
                          x=x-1;
                          y=y-1;
                          } 
                          if(board_Visible[x][y]=='#')
                          while(board_Hidden[x][y]=='@'&& count_p==0){
                            printf("Doste egkiri timi grammis kai stilis me basi ton pinaka:");
                                scanf("%d",&x);
                                scanf("%d",&y);
                                x=x-1;
                                y=y-1;
                            }
                            //elenxi egiri timi
                              while(x<0 || x>board_size1 && y<0 || y>board_size2){
                              printf("Doste egkiri timi grammis kai stilis me basi ton pinaka:");
                                  scanf("%d",&x);
                                  scanf("%d",&y);
                                  x=x-1;
                                  y=y-1;
                                
                              }
                              if((board_Hidden[x][y]=='@')&& (count_p>0)){
                                printf("YOU LOST!\n");
                                printf("Sto simio (%d,%d) iparxi narki @\n",x+1,y+1);
                                      exit_function();
                               
                              }
                          //openrecursive(x,y);
                  
                    int exit_loop = 0;
                    
                    //count_gia_epomeni_pista--;
                    exit_loop = openrecursive(x,y);//bazi 0 i 1 analoga to ti epistrefi i sinartisi
                   
                    for(i=x-1;i<=x+1 && exit_loop == 0;i++){
                      for(j=y-1;j<=y+1 && exit_loop == 0;j++){
                         
                        exit_loop = openrecursive(i,j);
                           
                      }
                    }
                    
                 
               
            k=1;
        printf("   ");
         for(j=1;j<board_size2+1;j++){
          printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<board_size2*2+3+1;j++){
          printf("-");
        }
        printf("\n");
            printf("%2d|",k);
            for(i=0;i<board_size1;i++){  
            for(j=0;j<board_size2;j++){
                 printf(" %c",board_Visible[i][j]);
                
                        
                }
                printf("\n");  
                ++k;
              if(k<=board_size1)
                printf("%2d|",k);  
             }
             k=0;
            printf("\n\n");

           
                for(i=0;i<board_size1;i++){  
            for(j=0;j<board_size2;j++){
       if((board_Visible[i][j]!='@')&&(board_Visible[i][j]!='#')){
                  count_gia_epomeni_pista--;
                   
       }
       
            }
            }

            printf("Koutakia pou apomenoun gia na pas stin epomeni pista:%d\n",count_gia_epomeni_pista-count_global);
            
}
                  





int mark(int x,int y){
       int i,j,k;
          printf("\n");  
            if(count_m>2){
            printf("EXETE EKSANTLISI OLES TIS PROSPATHIES SAS!");
              return 0;
              }
              printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y ton opio thelete na markarete:\n");
              scanf("%d",&x);
              scanf("%d",&y);
              x=x-1;
              y=y-1;
              //elenxi egiri timi
                while(x<0 || x>board_size1 && y<0 || y>board_size2){
                printf("Doste egkiri timi grammis kai stilis me basi ton pinaka:");
                    scanf("%d",&x);
                    scanf("%d",&y);
                    x=x-1;
                    y=y-1;
                }
                   
              
                while(board_Visible[x][y]!='#'){
                          printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y to opio den exi anixti:\n");
                          scanf("%d",&x);
                          scanf("%d",&y);
                          x=x-1;
                          y=y-1;
                         
                          if(board_Visible[x][y]=='#')
                          break;
                          }
                
           board_Visible[x][y]='@';
    
       
            k=1;
        printf("   ");
         for(j=1;j<board_size2+1;j++){
          printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<board_size2*2+3+1;j++){
          printf("-");
        }
        printf("\n");
            printf("%2d|",k);
            for(i=0;i<board_size1;i++){   
            for(j=0;j<board_size1;j++){
                 printf(" %c",board_Visible[i][j]);
                }
                printf("\n");  
                ++k;
              if(k<=board_size1)
                printf("%2d|",k);  
             }
             k=0;
            printf("\n\n");

    }
    
int cheat(int x,int y){
              printf("\n");  
              if(count_c>2){
              printf("EXETE EKSANTLISI OLES TIS PROSPATHIES SAS!");
              return 0;}
              printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y ton opio thelete na mathete ti kribete apo kato!:\n");
              scanf("%d",&x);
              scanf("%d",&y);
              x=x-1;
              y=y-1;
              
              if(board_Hidden[x][y]=='@')
              printf("Iparxi narki!");
              else if(board_Hidden[x][y]=='.')
              printf("Ine keno!");
              else{
               printf(" %c",board_Hidden[x][y]);
              }
              printf("\n\n");

}
int unmark(int x,int y){

 int i,j,k;
          printf("\n");  
            if(count_unm>2){
            printf("EXETE EKSANTLISI OLES TIS PROSPATHIES SAS!");
              return 0;}
              printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y ton opio thelete na ksemarkarete:\n");
              scanf("%d",&x);
              scanf("%d",&y);
              x=x-1;
              y=y-1;
              //elenxi egiri timi
                while(x<0 || x>board_size1 && y<0 || y>board_size2){
                printf("Doste egkiri timi grammis kai stilis me basi ton pinaka:");
                    scanf("%d",&x);
                    scanf("%d",&y);
                    x=x-1;
                    y=y-1;
                }
                
              
                while(board_Visible[x][y]!='@'){
                          printf("Doste arithmo gia tis grammes x kai arithmo gia tis grammes y to opio den exi anixti:\n");
                          scanf("%d",&x);
                          scanf("%d",&y);
                          x=x-1;
                          y=y-1;
                         
                          if(board_Visible[x][y]=='@')
                          break;
                          }
                      board_Visible[x][y]='#';


     k=1;
        printf("   ");
         for(j=1;j<board_size2+1;j++){
          printf("%2d",j);
        }
        printf("\n");
        for(j=1;j<board_size2*2+3+1;j++){
          printf("-");
        }
        printf("\n");
            printf("%2d|",k);
            for(i=0;i<board_size1;i++){   
            for(j=0;j<board_size1;j++){
                 printf(" %c",board_Visible[i][j]);
                }
                printf("\n");  
                ++k;
              if(k<=board_size1)
                printf("%2d|",k);  
             }
             k=0;
            printf("\n\n");



}
void exit_function(){
 exit(0);
}

                          