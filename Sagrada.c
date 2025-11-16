#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define RED "\x1B[31m"
#define GRN "\x1B[32m"
#define YEL "\x1B[33m"
#define BLU "\x1B[34m"
#define MAG "\x1B[35m"
#define RESET "\x1B[0m"

//the player's windows
char w1[5][11];
char w2[5][11];
//player structure
struct Player{
    char private_goals;
    char public_goalsl;
}player1,player2;
//dice structure
struct zar{
    int number;
    char color;
}z[5];
//dice bag structure
struct dice_bag{
    int c_rosu;
    int c_galben;
    int c_albastru;
    int c_verde;
    int c_mov;
    int c_total;
}dice;
//the remaining dice
void values_dice_bag()
{
    dice.c_rosu=18;
    dice.c_galben=18;
    dice.c_albastru=18;
    dice.c_mov=18;
    dice.c_verde=18;
    dice.c_total=90; 
}
//creating the windows and initializing them with '-'
void player_windows()
{
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        w1[i][j]='-';
        w1[i][j+1]='-';
        w2[i][j]='-';
        w2[i][j+1]='-';
        j++;
    }
   }
}
//this function randomly chooses numbers(chooses dice no)
void rand_zar_num()
{
    srand(time(0));
    for(int i=0;i<5;i++)
    {
        z[i].number=rand()%6+1;
    }
}
//this function randomly chooses colors(chooses dice color)
void rand_zar_color()
{   
    char c[6];
    c[1]='a';
    c[2]='m';
    c[3]='v';
    c[4]='r';
    c[5]='g';
    srand(time(0));
    for(int i=0;i<5;i++)
    {
        z[i].color=c[rand()%5+1];
        if(z[i].color=='a')
            dice.c_albastru--;
        if(z[i].color=='m')
            dice.c_mov--;
        if(z[i].color=='v')
            dice.c_verde--;
        if(z[i].color=='r')
            dice.c_rosu--;
        if(z[i].color=='g')
            dice.c_galben--;
    }
}
//the function chooses the private goals for the 2 players
void private_g()
{
    char c[6];
    c[1]='a';
    c[2]='m';
    c[3]='v';
    c[4]='r';
    c[5]='g';
    srand(time(0));
    int n=rand()%5+1;
    player1.private_goals=c[n];
    c[n]=0;
    player2.private_goals='0';
    while(player2.private_goals=='0')
    {
        int n2 = rand()%5+1;
        if(c[n2]!=0)
            player2.private_goals=c[n2];
    }
}
//the function chooses the 3 public goals+ar trebui alese din fisier
int public[3];
struct goal{
    int v;
}g1,g2,g3;
int public_g()
{
    int x;
    srand(time(0));
    char* s1=malloc(50*sizeof(char));
    char* s2=malloc(50*sizeof(char));
    char* s3=malloc(50*sizeof(char));
    char* s=malloc(200*sizeof(char));
    for(int i=0;i<3;i++)
    {
        public[i]=rand()%8+0;
    }
    FILE* file ;
    file= fopen("public_goals.txt", "r");
    if(file==NULL)
    {
        perror("error opening");
        return(-1);
    }
    while(fscanf(file,"%d",&x)==1)
    {
        if(x==public[0])
        {
            fgets(s1,50,file);
        }
        if(x==public[1])
        {
            fgets(s2,50,file);
        }
        if(x==public[2])
        {
            fgets(s3,50,file);
        }
        if((x!=public[0])&&(x!=public[1])&&(x!=public[2]))
        {
            fgets(s,50,file);
            
        }
    }
    g1.v=public[0];
    g2.v=public[1];
    g3.v=public[2];
    fprintf(stdout,"%s",s1);
    fprintf(stdout,"%s",s2);
    fprintf(stdout,"%s",s3);
    free(s1);
    free(s2); 
    free(s3);
    free(s);
    fclose(file);
}


//this function puts the chosen layout in the first player's window
void window_layout_player1()
{
    int nb;
    printf("player 1 choose a window layout: ");
    scanf("%d",&nb);
    switch (nb)
    {
    case 1:
        w1[1][3]='6';
        w1[1][9]='3';
        w1[2][1]='5';
        w1[2][5]='3';
        w1[3][3]='2';
        w1[3][7]='1';
        w1[4][3]='1';
        w1[4][5]='5';
        w1[4][9]='4';
        w1[1][2]='m';
        w1[2][4]='m';
        w1[3][6]='m';
        w1[4][8]='m';
        break;
    case 2:
        w1[1][5]='2';
        w1[1][9]='6';
        w1[2][3]='4';
        w1[2][7]='5';
        w1[3][9]='5';
        w1[4][1]='1';
        w1[4][3]='2';
        w1[4][7]='3';
        w1[1][2]='g';
        w1[2][10]='g';
        w1[3][8]='g';
        w1[4][6]='g';
        break;
    case 3:
        w1[1][5]='6';
        w1[2][3]='1';
        w1[2][5]='5';
        w1[2][9]='2';
        w1[3][1]='3';
        w1[4][5]='4';
        w1[4][7]='3';
        w1[1][2]='g';
        w1[3][4]='g';
        w1[3][6]='r';
        w1[3][8]='m';
        w1[4][10]='r';
        break;
    case 4:
        w1[1][5]='1';
        w1[2][1]='1';
        w1[2][5]='3';
        w1[2][9]='2';
        w1[3][3]='5';
        w1[3][5]='4';
        w1[3][7]='6';
        w1[4][5]='5';
        w1[2][4]='v';
        w1[2][8]='a';
        w1[3][2]='a';
        w1[3][10]='v';
        w1[4][4]='a';
        w1[4][8]='v';
        break;
    case 5:
        w1[1][1]='4';
        w1[1][5]='2';
        w1[1][7]='5';
        w1[2][5]='6';
        w1[2][9]='2';
        w1[3][3]='3';
        w1[3][7]='4';
        w1[4][1]='5';
        w1[4][5]='1';
        w1[1][10]='v';
        w1[2][8]='v';
        w1[3][6]='v';
        w1[4][4]='v';
        break;
    case 6:
        w1[1][1]='3';
        w1[1][3]='4';
        w1[1][5]='1';
        w1[1][7]='5';
        w1[2][3]='6';
        w1[2][5]='2';
        w1[4][1]='5';
        w1[4][9]='6';
        w1[2][10]='g';
        w1[3][8]='g';
        w1[3][10]='r';
        w1[4][6]='g';
        w1[4][8]='r';
        break;
    
    default:
        printf("incorect");
        window_layout_player1();
        break;
    }
}
//this function puts the chosen layout in the second player's window
void window_layout_player2()
{
    int nb;
    printf("player 2 choose a window layout: ");
    scanf("%d",&nb);
    switch (nb)
    {
    case 1:
        w2[1][3]='6';
        w2[1][9]='3';
        w2[2][1]='5';
        w2[2][5]='3';
        w2[3][3]='2';
        w2[3][7]='1';
        w2[4][3]='1';
        w2[4][5]='5';
        w2[4][9]='4';
        w2[1][2]='m';
        w2[2][4]='m';
        w2[3][6]='m';
        w2[4][8]='m';
        break;
    case 2:
        w2[1][5]='2';
        w2[1][9]='6';
        w2[2][3]='4';
        w2[2][7]='5';
        w2[3][9]='5';
        w2[4][1]='1';
        w2[4][3]='2';
        w2[4][7]='3';
        w2[1][2]='g';
        w2[2][10]='g';
        w2[3][8]='g';
        w2[4][6]='g';
        break;
    case 3:
        w2[1][5]='6';
        w2[2][3]='1';
        w2[2][5]='5';
        w2[2][9]='2';
        w2[3][1]='3';
        w2[4][5]='4';
        w2[4][7]='3';
        w2[1][2]='g';
        w2[3][4]='g';
        w2[3][6]='r';
        w2[3][8]='m';
        w2[4][10]='r';
        break;
    case 4:
        w2[1][5]='1';
        w2[2][1]='1';
        w2[2][5]='3';
        w2[2][9]='2';
        w2[3][3]='5';
        w2[3][5]='4';
        w2[3][7]='6';
        w2[4][5]='5';
        w2[2][4]='v';
        w2[2][8]='a';
        w2[3][2]='a';
        w2[3][10]='v';
        w2[4][4]='a';
        w2[4][8]='v';
        break;
    case 5:
        w2[1][1]='4';
        w2[1][5]='2';
        w2[1][7]='5';
        w2[2][5]='6';
        w2[2][9]='2';
        w2[3][3]='3';
        w2[3][7]='4';
        w2[4][1]='5';
        w2[4][5]='1';
        w2[1][10]='v';
        w2[2][8]='v';
        w2[3][6]='v';
        w2[4][4]='v';
        break;
    case 6:
        w2[1][1]='3';
        w2[1][3]='4';
        w2[1][5]='1';
        w2[1][7]='5';
        w2[2][3]='6';
        w2[2][5]='2';
        w2[4][1]='5';
        w2[4][9]='6';
        w2[2][10]='g';
        w2[3][8]='g';
        w2[3][10]='r';
        w2[4][6]='g';
        w2[4][8]='r';
        break;
    
    default:
        printf("incorect");
        window_layout_player2();
        break;
    }
}
void choose_pos_player1()
{
    printf("Your position can be: ");
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]!='-' && w1[i][j+1]!='-')
        {
            if((i-1>=1 && j-2>=1)&&(w1[i-1][j-2]=='-' || w1[i-1][j-1]=='-'))
                printf("%d %d,", i-1, j-2);
            if((i-1>=1)&&(w1[i-1][j]=='-' || w1[i-1][j+1]=='-'))
                printf("%d %d,", i-1, j);
            if((i-1>=1 && j+2<=10)&&(w1[i-1][j+2]=='-' || w1[i-1][j+3]=='-'))
                printf("%d %d,", i-1, j+2);
            if((j+2<=10)&&(w1[i][j+2]=='-' || w1[i][j+3]=='-'))
                printf("%d %d,", i, j+2);
            if((i+1<=4 && j+2<=10)&&(w1[i+1][j+2]=='-' || w1[i+1][j+3]=='-'))
                printf("%d %d,", i+1, j+2);
            if((i+1<=4)&&(w1[i+1][j]=='-' || w1[i+1][j+1]=='-'))
                printf("%d %d,", i+1, j);
            if((i+1<=4 && j-2>=1)&&(w1[i+1][j-2]=='-' || w1[i+1][j-1]=='-'))
                printf("%d %d,", i+1, j-2);
            if((j-2>=1)&&(w1[i][j-2]=='-' || w1[i][j-1]=='-'))
                printf("%d %d,", i, j-2);
        }
        j++;
    }
   }
}
void choose_pos_player2()
{
    printf("Your position can be: ");
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]!='-' && w2[i][j+1]!='-')
        {
            if((i-1>=1 && j-2>=1)&&(w2[i-1][j-2]=='-' || w2[i-1][j-1]=='-'))
                printf("%d %d,", i-1, j-2);
            if((i-1>=1)&&(w2[i-1][j]=='-' || w2[i-1][j+1]=='-'))
                printf("%d %d,", i-1, j);
            if((i-1>=1 && j+2<=10)&&(w2[i-1][j+2]=='-' || w2[i-1][j+3]=='-'))
                printf("%d %d,", i-1, j+2);
            if((j+2<=10)&&(w2[i][j+2]=='-' || w2[i][j+3]=='-'))
                printf("%d %d,", i, j+2);
            if((i+1<=4 && j+2<=10)&&(w2[i+1][j+2]=='-' || w2[i+1][j+3]=='-'))
                printf("%d %d,", i+1, j+2);
            if((i+1<=4)&&(w2[i+1][j]=='-' || w2[i+1][j+1]=='-'))
                printf("%d %d,", i+1, j);
            if((i+1<=4 && j-2>=1)&&(w2[i+1][j-2]=='-' || w2[i+1][j-1]=='-'))
                printf("%d %d,", i+1, j-2);
            if((j-2>=1)&&(w2[i][j-2]=='-' || w2[i][j-1]=='-'))
                printf("%d %d,", i, j-2);
        }
        j++;
    }
   }
}
int check_pos_player1(int n, char c, int ok, int pos1, int pos2)
{
    if(w1[pos1][pos2]=='-'&&w1[pos1][pos2+1]=='-')
        { 
            w1[pos1][pos2]=n+'0';
            w1[pos1][pos2+1]=c;
            ok=1;
        }
    else
        {
            if(w1[pos1][pos2]==(n+'0'))
                {
                    w1[pos1][pos2+1]=c;
                    ok=1;
                }
            else
                {
                    if(w1[pos1][pos2+1]==c)
                        {
                            w1[pos1][pos2]=n+'0';
                            ok=1;
                        }
                }
        }
    return ok;
}
int check_pos_player2(int n, char c, int ok, int pos1, int pos2)
{
     if(w2[pos1][pos2]=='-'&&w2[pos1][pos2+1]=='-')
        { 
            w2[pos1][pos2]=n+'0';
            w2[pos1][pos2+1]=c;
            ok=1;
        }
     else
        {
            if(w2[pos1][pos2]==(n+'0'))
            {
                w2[pos1][pos2+1]=c;
                ok=1;
            }
            else
                {
                    if(w2[pos1][pos2+1]==c)
                        {
                            w2[pos1][pos2]=n+'0';
                                ok=1;
                        }
                }
        }
    
    return ok;
}
void print_player1()
{
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j+1]=='-')
        {
            printf("%c",w1[i][j]);
            printf("%c ",w1[i][j+1]);
        }
        if(w1[i][j+1]=='r')
            {
                printf(RED "%c" RESET,w1[i][j]);
                printf(RED "%c " RESET,w1[i][j+1]);
            }
        if(w1[i][j+1]=='v')
            {
                printf(GRN "%c" RESET,w1[i][j]);
                printf(GRN "%c " RESET,w1[i][j+1]);
            }
        if(w1[i][j+1]=='g')
            {
                printf(YEL "%c" RESET,w1[i][j]);
                printf(YEL "%c " RESET,w1[i][j+1]);
            }
        if(w1[i][j+1]=='a')
            {
                printf(BLU "%c" RESET,w1[i][j]);
                printf(BLU "%c " RESET,w1[i][j+1]);
            }
        if(w1[i][j+1]=='m')
            {
                printf(MAG "%c" RESET,w1[i][j]);
                printf(MAG "%c " RESET,w1[i][j+1]);
            }
        j++;
    }
    printf("\n");
   }
}
void print_player2()
{
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j+1]=='-')
        {    
            printf("%c",w2[i][j]);
            printf("%c ",w2[i][j+1]);
        }
        if(w2[i][j+1]=='r')
            {
                printf(RED "%c" RESET,w2[i][j]);
                printf(RED "%c " RESET,w2[i][j+1]);
            }
        if(w2[i][j+1]=='v')
            {
                printf(GRN "%c" RESET,w2[i][j]);
                printf(GRN "%c " RESET,w2[i][j+1]);
            }
        if(w2[i][j+1]=='g')
            {
                printf(YEL "%c" RESET,w2[i][j]);
                printf(YEL "%c " RESET,w2[i][j+1]);
            }
        if(w2[i][j+1]=='a')
            {
                printf(BLU "%c" RESET,w2[i][j]);
                printf(BLU "%c " RESET,w2[i][j+1]);
            }
        if(w2[i][j+1]=='m')
            {
                printf(MAG "%c" RESET,w2[i][j]);
                printf(MAG "%c " RESET,w2[i][j+1]);
            }
        j++;
    }
    printf("\n");
   }
}
void elim_print_dice(int n, char c)
{
   int ok=0;
   for(int i=0;i<5;i++)
    {
        if(z[i].number==n&&z[i].color==c&&ok==0)
        {   
            z[i].number=0;
            z[i].color='0';
            ok=1;
        }
    }
    printf("The remaining dice are: ");
    for(int i=0;i<5;i++)
    {
        if(z[i].number!=0)
            printf("%d",z[i].number);
        if(z[i].color!='0')
            printf("%c ",z[i].color);
    }
}
void odd_round(int r)
{
    int n,ok=0,pos1,pos2;
    char c;
    printf("Player 1 these are your private goals:");
    printf("The color %c gives you extra points",player1.private_goals);
    printf("Player 1 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    int contor=0;
    if(r==1)
    {
        while(ok==0)
        {
            printf("Your position can be: 1 1,1 3,1 5,1 7,1 9,2 9,3 9,4 9,4 7,4 5,4 3,4 1,3 1,2 1 ");
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player1(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    }
    else
    {
        while(ok==0)
        {
            choose_pos_player1();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player1(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    }
    print_player1();
    elim_print_dice(n,c);
    printf("Player 2 these are your private goals:");
    printf("The color %c gives you extra points",player2.private_goals);
    printf("Player 2 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    contor=0;
    if(r==1)
    {
        while(ok==0)
        {
            printf("Your position can be: 1 1,1 3,1 5,1 7,1 9,2 9,3 9,4 9,4 7,4 5,4 3,4 1,3 1,2 1 ");
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player2(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    }
    else
    {
        while(ok==0)
        {
            choose_pos_player2();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player2(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    }
    print_player2();
    elim_print_dice(n,c);
    printf("Player 2 these are your private goals:");
    printf("The color %c gives you extra points",player2.private_goals);
    printf("Player 2 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    contor=0;
    while(ok==0)
        {
            choose_pos_player2();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player2(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    print_player2();
    elim_print_dice(n,c);
    printf("Player 1 these are your private goals:");
    printf("The color %c gives you extra points",player1.private_goals);
    printf("Player 1 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    contor=0;
    while(ok==0)
        {
            choose_pos_player1();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player1(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    print_player1();
}
void even_round()
{
    int n,ok=0,pos1,pos2;
    char c;
    printf("Player 2 these are your private goals:");
    printf("The color %c gives you extra points",player2.private_goals);
    printf("Player 2 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    int contor=0;
    while(ok==0)
        {
            choose_pos_player2();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player2(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    print_player2();
    elim_print_dice(n,c);
    printf("Player 1 these are your private goals:");
    printf("The color %c gives you extra points",player1.private_goals);
    printf("Player 1 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    contor=0;
    while(ok==0)
        {
            choose_pos_player1();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2)); 
            if(check_pos_player1(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    print_player1();
    elim_print_dice(n,c);
    printf("Player 1 these are your private goals:");
    printf("The color %c gives you extra points",player1.private_goals);
    printf("Player 1 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    contor=0;
    while(ok==0)
        {
            choose_pos_player1();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player1(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    print_player1();
    elim_print_dice(n,c);
    printf("Player 2 these are your private goals:");
    printf("The color %c gives you extra points",player2.private_goals);
    printf("Player 2 choose your dice ");
    scanf("%d",&n);
    scanf("%c",&c);
    ok=0;
    contor=0;
    while(ok==0)
        {
            choose_pos_player2();
            scanf("%d", &(pos1));
            scanf("%d",&(pos2));
            if(check_pos_player2(n,c,ok,pos1,pos2)==0)
            {    
                printf("You can't place your dice here. Choose another position\n");
                contor++;
            }
            else
                ok=1;
            if(contor==3)
                ok=1;
        }
    print_player2();
}
int count_pts_goal0_p1()
{
    int ok=1,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]!='-'&&w1[i][j+1]!='-'&&ok==1)
            {
                if(w1[i][j+1]==w1[i][j+3])
                    ok=0;
            }
            else
                ok=0;
        j++;
    }
    if(ok==1)
        p=p+6;
    ok=1;
   }
   return p;
}
int count_pts_goal0_p2()
{
    int ok=1,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]!='-'&&w2[i][j+1]!='-'&&ok==1)
            {
                if(w2[i][j+1]==w2[i][j+3])
                    ok=0;
            }
            else
                ok=0;
        j++;
    }
    if(ok==1)
        p=p+6;
    ok=1;
   }
   return p;
}
int count_pts_goal1_p1()
{
    int ok=1,p=0;
    for(int j=1;j<10;j++)
    {
        for(int i=1;i<=4;i++)
        {
            if(w1[i][j]!='-'&&w1[i][j+1]!='-'&&ok==1)
            {
                if(w1[i][j+1]==w1[i+1][j+1])
                    ok=0;
            }
            else
                ok=0;
        }
        j++;
        if(ok==1)
            p=p+5;
        ok=1;
    }
    return p;
}
int count_pts_goal1_p2()
{
    int ok=1,p=0;
    for(int j=1;j<10;j++)
    {
        for(int i=1;i<=4;i++)
        {
            if(w2[i][j]!='-'&&w2[i][j+1]!='-'&&ok==1)
            {
                if(w2[i][j+1]==w2[i+1][j+1])
                    ok=0;
            }
            else
                ok=0;
        }
        j++;
        if(ok==1)
            p=p+5;
        ok=1;
    }
    return p;
}
int count_pts_goal2_p1()
{
    int ok=1,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]!='-'&&w1[i][j+1]!='-'&&ok==1)
            {
                if(w1[i][j]==w1[i][j+2])
                    ok=0;
            }
            else
                ok=0;
        j++;
    }
    if(ok==1)
        p=p+6;
    ok=1;
   }
   return p;
}
int count_pts_goal2_p2()
{
    int ok=1,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]!='-'&&w2[i][j+1]!='-'&&ok==1)
            {
                if(w2[i][j]==w2[i][j+2])
                    ok=0;
            }
            else
                ok=0;
        j++;
    }
    if(ok==1)
        p=p+6;
    ok=1;
   }
   return p;
}
int count_pts_goal3_p1()
{
    int v[7],p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]!='-'&&w1[i][j+1]!='-')
        {
            v[w1[i][j]-'0']++;
        }
        j++;
    }
   }
   int min=3;
    for(int i=1;i<=6;i++)
    {
        if(v[i]<3)
            min=v[i];
    }
    p=p+(5*min);
    return p;
}
int count_pts_goal3_p2()
{
    int v[7],p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]!='-'&&w2[i][j+1]!='-')
        {
            v[w2[i][j]-'0']++;
        }
        j++;
    }
   }
   int min=3;
    for(int i=1;i<=6;i++)
    {
        if(v[i]<3)
            min=v[i];
    }
    p=p+(5*min);
    return p;
}
int count_pts_goal4_p1()
{
    int cr=0,cg=0,ca=0,cm=0,cv=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]!='-'&&w1[i][j+1]!='-')
        {
            if(w1[i][j+1]=='r')
                cr++;
            if(w1[i][j+1]=='g')
                cg++;
            if(w1[i][j+1]=='a')
                ca++;
            if(w1[i][j+1]=='m')
                cm++;
            if(w1[i][j+1]=='v')
                cv++;
        }
        j++;
    }
   }
    int min=cr;
    if(cg<min)
        min=cg;
    if(ca<min)
        min=ca;
    if(cm<min)
        min=cm;
    if(cv<min)
        min=cv;
    p=p+(4*min);
    return p;
}
int count_pts_goal4_p2()
{
    int cr=0,cg=0,ca=0,cm=0,cv=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]!='-'&&w2[i][j+1]!='-')
        {
            if(w2[i][j+1]=='r')
                cr++;
            if(w2[i][j+1]=='g')
                cg++;
            if(w2[i][j+1]=='a')
                ca++;
            if(w2[i][j+1]=='m')
                cm++;
            if(w2[i][j+1]=='v')
                cv++;
        }
        j++;
    }
   }
    int min=cr;
    if(cg<min)
        min=cg;
    if(ca<min)
        min=ca;
    if(cm<min)
        min=cm;
    if(cv<min)
        min=cv;
    p=p+(4*min);
    return p;
}
int count_pts_goal5_p1()
{
    int ok=1,p=0;
    for(int j=1;j<10;j++)
    {
        for(int i=1;i<=4;i++)
        {
            if(w1[i][j]!='-'&&w1[i][j+1]!='-'&&ok==1)
            {
                if(w1[i][j]==w1[i+1][j])
                    ok=0;
            }
            else
                ok=0;
        }
        j++;
        if(ok==1)
            p=p+4;
        ok=1;
    }
    return p;
}
int count_pts_goal5_p2()
{
    int ok=1,p=0;
    for(int j=1;j<10;j++)
    {
        for(int i=1;i<=4;i++)
        {
            if(w2[i][j]!='-'&&w2[i][j+1]!='-'&&ok==1)
            {
                if(w2[i][j]==w2[i+1][j])
                    ok=0;
            }
            else
                ok=0;
        }
        j++;
        if(ok==1)
            p=p+4;
        ok=1;
    }
    return p;
}
int count_pts_goal6_p1()
{
    int c5=0,c6=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]=='5')
            c5++;
        if(w1[i][j]=='6')
            c6++;
        j++;
    }
   }
    if(c5<c6)
        p=p+(2*c5);
    else
        p=p+(2*c6);
    return p;
}
int count_pts_goal6_p2()
{
    int c5=0,c6=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]=='5')
            c5++;
        if(w2[i][j]=='6')
            c6++;
        j++;
    }
   }
    if(c5<c6)
        p=p+(2*c5);
    else
        p=p+(2*c6);
    return p;
}
int count_pts_goal7_p1()
{
    int c3=0,c4=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]=='3')
            c3++;
        if(w1[i][j]=='4')
            c4++;
        j++;
    }
   }
    if(c3<c4)
        p=p+(2*c3);
    else
        p=p+(2*c4);
    return p;
}
int count_pts_goal7_p2()
{
    int c3=0,c4=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]=='3')
            c3++;
        if(w2[i][j]=='4')
            c4++;
        j++;
    }
   }
    if(c3<c4)
        p=p+(2*c3);
    else
        p=p+(2*c4);
    return p;
}
int count_pts_goal8_p1()
{
    int c1=0,c2=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]=='1')
            c1++;
        if(w1[i][j]=='2')
            c2++;
        j++;
    }
   }
    if(c1<c2)
        p=p+(2*c1);
    else
        p=p+(2*c2);
    return p;
}
int count_pts_goal8_p2()
{
    int c1=0,c2=0,p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]=='1')
            c1++;
        if(w2[i][j]=='2')
            c2++;
        j++;
    }
   }
    if(c1<c2)
        p=p+(2*c1);
    else
        p=p+(2*c2);
    return p;
}
int count_pts_private_p1()
{
    int p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j+1]==player1.private_goals)
            p=p+(w1[i][j]-'0');
        j++;
    }
   }
   return p;
}
int count_pts_private_p2()
{
    int p=0;
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j+1]==player1.private_goals)
            p=p+(w2[i][j]-'0');
        j++;
    }
   }
   return p;
}
int count_total_p1()
{
    int p=0;
    if(g1.v==0||g2.v==0||g3.v==0)
        p=p+count_pts_goal0_p1();
    if(g1.v==1||g2.v==1||g3.v==1)
        p=p+count_pts_goal1_p1();
    if(g1.v==2||g2.v==2||g3.v==2)
        p=p+count_pts_goal2_p1();
    if(g1.v==3||g2.v==3||g3.v==3)
        p=p+count_pts_goal3_p1();
    if(g1.v==4||g2.v==4||g3.v==4)
        p=p+count_pts_goal4_p1();
    if(g1.v==5||g2.v==5||g3.v==5)
        p=p+count_pts_goal5_p1();
    if(g1.v==6||g2.v==6||g3.v==6)
        p=p+count_pts_goal6_p1();
    if(g1.v==7||g2.v==7||g3.v==7)
        p=p+count_pts_goal7_p1();
    if(g1.v==8||g2.v==8||g3.v==8)
        p=p+count_pts_goal8_p1();
    p=p+count_pts_private_p1();
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w1[i][j]=='-'||w1[i][j+1]=='-')
            p=p-1;
        j++;
    }
   }
   return p;
}
int count_total_p2()
{
    int p=0;
    if(g1.v==0||g2.v==0||g3.v==0)
        p=p+count_pts_goal0_p2();
    if(g1.v==1||g2.v==1||g3.v==1)
        p=p+count_pts_goal1_p2();
    if(g1.v==2||g2.v==2||g3.v==2)
        p=p+count_pts_goal2_p2();
    if(g1.v==3||g2.v==3||g3.v==3)
        p=p+count_pts_goal3_p2();
    if(g1.v==4||g2.v==4||g3.v==4)
        p=p+count_pts_goal4_p2();
    if(g1.v==5||g2.v==5||g3.v==5)
        p=p+count_pts_goal5_p2();
    if(g1.v==6||g2.v==6||g3.v==6)
        p=p+count_pts_goal6_p2();
    if(g1.v==7||g2.v==7||g3.v==7)
        p=p+count_pts_goal7_p2();
    if(g1.v==8||g2.v==8||g3.v==8)
        p=p+count_pts_goal8_p2();
    p=p+count_pts_private_p2();
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        if(w2[i][j]=='-'||w2[i][j+1]=='-')
            p=p-1;
        j++;
    }
   }
   return p;
}
int main(){
    int round = 0;
    int player1_points=0, player2_points=0;
    player_windows();
    public_g();
    private_g();
    window_layout_player1();
    printf("This is your chosen layout\n");
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        printf("%c",w1[i][j]);
        printf("%c ",w1[i][j+1]);
        j++;
    }
    printf("\n");
   }
    window_layout_player2();
    for(int i=1;i<=4;i++)
   {
    for(int j=1;j<=10;j++)
    {
        printf("%c",w2[i][j]);
        printf("%c ",w2[i][j+1]);
        j++;
    }
    printf("\n");
   }
   for(round =1; round <=10;round ++)
   {
    printf("ROUND %d\n",round);
    rand_zar_num();
    rand_zar_color(); 
    printf("The chosen dices are:");
    for(int i=0;i<5;i++)
    {
        printf("%d",z[i].number);
        printf("%c ",z[i].color);
    }
    if(round%2!=0)
        odd_round(round); 
    else
        even_round();
    dice.c_total=dice.c_total-5;
    }
    /*if(count_total_p1()<count_total_p2())
        printf("The winner is PLAYER 1!! %d",count_total_p1());
    else
        printf("The winner is PLAYEr 2!! %d",count_total_p2());*/
    return 0;
}