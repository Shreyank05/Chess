#include<raylib.h>
#include<algorithm>
using namespace std;
enum piecetype
{
    pawn,horse,bishop,king,queen,rook

};

 class Piece 
    {
   public:
   piecetype type;
     int row;
     int col;
     bool alive;
     char colour;
     bool firstmove;
     };

bool CanCapture(Piece &prey,Piece &pred)
{
  switch(pred.type)
  {             

    case pawn : if(pred.colour=='w')
                { if( (prey.row==pred.row-1 && prey.col==pred.col+1) || (prey.row==pred.row-1 && prey.col==pred.col-1))
                  return true;
                  else
                  return false;
                }
                else
                {
                  if( (prey.row==pred.row+1 && prey.col==pred.col+1) || (prey.row==pred.row+1 && prey.col==pred.col-1))
                  return true;
                  else
                  return false;  
                }
    
    
    default : return true;
  }  
}

bool IsLegal(Piece &p,int row,int col,Piece piece[])
{
    switch(p.type)
    {
        case pawn : {
                       if(p.colour=='w')
                       {
                        if(p.row==6)
                        { 
                            if(row==p.row-2 && col==p.col|| row==p.row-1 && col==p.col)
                            return true;
                            return false;
                        }
                        else
                        if(row==p.row-1 && col==p.col)
                        return true;
                        return false;
                       } 
                       else
                       {
                        if(p.row==1)
                        {
                            if(row==p.row+2 && col==p.col || row==p.row+1 && col==p.col)
                            return true;
                            return false;
                        }
                        else
                        if(row==p.row+1 && col==p.col)
                        return true;
                        return false;
                       } 
                    }
        case horse:
                    {
                    if( (row==p.row+1 && col==p.col+2) || 
                        (row==p.row+1 && col==p.col-2) ||
                        (row==p.row+2 && col==p.col+1) ||
                        (row==p.row+2 && col==p.col-1) ||
                        (row==p.row-1 && col==p.col+2) || 
                        (row==p.row-1 && col==p.col-2) ||
                        (row==p.row-2 && col==p.col+1) ||
                        (row==p.row-2 && col==p.col-1)
                    )
                    return true;
                    return false;
                }
     case rook:    {
                    if(p.col==col)
                    {
                    
                    for(int i=min(p.row,row)+1;i<max(p.row,row);i++)
                        for(int j=0;j<32;j++)
                        {
                            if(piece[j].row==i && piece[j].col==col)
                            return false;
                        }
                        p.firstmove=false;
                      return true;  
                    }
                else
                   if(p.row==row)
                   {
                    
                    for(int i=min(p.col,col)+1;i<max(p.col,col);i++)
                        for(int j=0;j<32;j++)
                        {
                            if(piece[j].col==i && piece[j].row==row)
                            return false;
                        }
                        p.firstmove=false;
                      return true;  
                    }
                    return false;
                }
    
        case bishop: {
                     int rdistance=abs(row-p.row);
                     int cdistance=abs(col-p.col);
                     
                     if(rdistance==cdistance && rdistance!=0)
                     {
                        int rowinc=row-p.row>0 ? 1 : -1;
                        int colinc=col-p.col>0 ? 1 :-1;

                        int r=p.row+rowinc;
                        int c=p.col+colinc;
                while(r!=row && c!=col)
                    {
                        for(int j=0;j<32;j++)
                    {
                        if(piece[j].row==r && piece[j].col==c)
                        return false; 
                    }
                    r=r+rowinc;
                    c=c+colinc;
                     }
                     return true;
                    }
                   return false;
                    }  
        case queen ://rook    
                    
                    if(p.col==col)
                    {
                    
                    for(int i=min(p.row,row)+1;i<max(p.row,row);i++)
                        for(int j=0;j<32;j++)
                        {
                            if(piece[j].row==i && piece[j].col==col)
                            return false;
                        }

                      return true;  
                    }
                else
                   if(p.row==row)
                   {
                    
                    for(int i=min(p.col,col)+1;i<max(p.col,col);i++)
                        for(int j=0;j<32;j++)
                        {
                            if(piece[j].col==i && piece[j].row==row)
                            return false;
                        }

                      return true;  
                    }
                
                else
                //bishop
                {
                     int rdistance=abs(row-p.row);
                     int cdistance=abs(col-p.col);
                     
                     if(rdistance==cdistance)
                     {
                        int rowinc=row-p.row>0 ? 1 : -1;
                        int colinc=col-p.col>0 ? 1 :-1;

                        int r=p.row+rowinc;
                        int c=p.col+colinc;
                while(r!=row && c!=col)
                    {
                        for(int j=0;j<32;j++)
                    {
                        if(piece[j].row==r && piece[j].col==c)
                        return false; 
                    }
                    r=r+rowinc;
                    c=c+colinc;
                     }
                     return true;
                    }
                   return false;
                    } 
        case king: if(abs(p.row-row)<=1 && abs(p.col-col)<=1)
                    {
                    p.firstmove=false;
                    return true;
                    }
                    else
                    if(p.firstmove==true && p.colour=='w')
                    {
                        if(col==p.col+2)
                        {
                         for(int i=0;i<32;i++)
                         if(piece[i].col==p.col+1 && piece[i].row==p.row || piece[i].col==p.col+2 && piece[i].row==p.row )
                         return false;
                         else
                         {
                            if(piece[15].type==rook && piece[15].firstmove==true)
                            {
                            piece[15].col=p.col+1;
                            p.firstmove=false;
                            return true;
                            }
                            else
                            return false;
                         }
                        }
                        else if(col==p.col-2)
                        {
                         for(int i=0;i<32;i++)
                         if(piece[i].col==p.col-1 && piece[i].row==p.row || piece[i].col==p.col-2 && piece[i].row==p.row || piece[i].col==p.col-3 && piece[i].row==p.row)
                         return false;
                         else
                         {
                            if(piece[8].type==rook && piece[8].firstmove==true)
                            {
                            piece[8].col=p.col-1;
                            p.firstmove=false;
                            return true;
                            }
                         }
                        }
                        

                    }
                    else
                     if(p.firstmove==true && p.colour=='b')
                    {
                        if(col==p.col+2)
                        {
                         for(int i=0;i<32;i++)
                         if(piece[i].col==col+1 && piece[i].row==row || piece[i].col==col+2 && piece[i].row==row )
                         return false;
                         else
                         {
                            if(piece[31].type==rook && piece[31].firstmove==true)
                         {
                            piece[31].col=p.col+1;
                            p.firstmove=false;
                            return true;
                         }
                         }
                        }
                        else if(col==p.col-2)
                        {
                         for(int i=0;i<32;i++)
                         if(piece[i].col==col-1 && piece[i].row==row || piece[i].col==col-2 && piece[i].row==row || piece[i].col==col-3 && piece[i].row==row)
                         return false;
                         else
                         {
                            if(piece[24].type==rook && piece[24].firstmove==true)
                            {
                            piece[24].col=p.col-1;
                            p.firstmove=false;
                            return true;
                            }
                         }
                        }

                    }
                    return false;

    

        default : return true;
            
    }
}
     
 bool IsCheck(Piece piece[],char x)
 {  int krow;
    int kcol;
    int idx;
for(int i=0;i<32;i++)
 if(piece[i].type==king && piece[i].colour==x && piece[i].alive==true)
 {
    idx=i;
    krow=piece[i].row;
    kcol=piece[i].col;
 }
 for(int i=0;i<32;i++)
 {
    if(piece[i].colour!=x && piece[i].alive==true)
    {
        if(piece[i].type==pawn && CanCapture(piece[idx],piece[i]))
        return true;
        else
        {
            if(IsLegal(piece[i],krow,kcol,piece)==true)
            return true;
        }
    
        
         
    }
 }
 return false;
 }  

bool IsCheckmate(Piece piece[],char x)
{
    if(IsCheck(piece,x)==false)
    return false;
    int tempdead;
    bool captured;
    for(int i=0;i<32;i++)
    {
        if(piece[i].alive==true && piece[i].colour==x)
        {
            for(int row=0;row<8;row++)
            for(int col=0;col<8;col++)
            {
                if(IsLegal(piece[i],row,col,piece)==true)
                {
                     int tempr= piece[i].row;
                     int tempc=piece[i].col;
                     for(int j=0;j<32;j++)
                     {
                        if(piece[j].row==row && piece[j].col==col && piece[j].colour!=x )
                        {
                            piece[j].alive=false;
                            tempdead=j;
                            captured=true;
                        }
                     }
                     piece[i].row = row;
                     piece[i].col = col;
                    if(IsCheck(piece,x)==false)
                        {
                    
                        piece[i].row = tempr;
                        piece[i].col = tempc;
                        if(captured==true)
                        { 
                        piece[tempdead].alive=true;
                        captured=false;
                        }
                        return false;
            }
            else
                {
                   piece[i].row = tempr;
                   piece[i].col = tempc ;
                }

                }
            }
        }
    }
    return true;
}
   
int main()

{int x,y; 
    int margin=80;
    int tile=180;
    

    Piece piece[32];
    for(int i=0;i<8;i++)
    {
    piece[i]={pawn,6,i,true,'w'};
    }
    //backrank
    piece[8]={rook,7,0,true,'w',true};
    piece[9]={horse,7,1,true,'w'};
    piece[10]={bishop,7,2,true,'w'};
    piece[11]={queen,7,3,true,'w'};
    piece[12]={king,7,4,true,'w',true};
    piece[13]={bishop,7,5,true,'w'};
    piece[14]={horse,7,6,true,'w'};
    piece[15]={rook,7,7,true,'w',true};

    for(int i=16;i<24;i++)
    {
    piece[i]={pawn,1,i-16,true,'b'};
    }
    //backrank
    piece[24]={rook,0,0,true,'b',true};
    piece[25]={horse,0,1,true,'b'};
    piece[26]={bishop,0,2,true,'b'};
    piece[27]={queen,0,3,true,'b'};
    piece[28]={king,0,4,true,'b',true};
    piece[29]={bishop,0,5,true,'b'};
    piece[30]={horse,0,6,true,'b'};
    piece[31]={rook,0,7,true,'b',true};
   
    Color b;
    Color green={20,160,133,255};
 InitWindow(1600,1600,"chess");
 SetTargetFPS(60);

 //gameloop
 bool mate=false;int mateidx;
 int selected=-1;
char flag='w';
Texture2D wp = LoadTexture("resources/wp.png");
Texture2D bp = LoadTexture("resources/bp.png");
Texture2D wk = LoadTexture("resources/wk.png");
Texture2D bk = LoadTexture("resources/bk.png");
Texture2D wq = LoadTexture("resources/wq.png");
Texture2D bq = LoadTexture("resources/bq.png");
Texture2D bn = LoadTexture("resources/bn.png");
Texture2D wn = LoadTexture("resources/wn.png");
Texture2D bb = LoadTexture("resources/bb.png");
Texture2D wb = LoadTexture("resources/wb.png");
Texture2D wr= LoadTexture("resources/wr.png");
Texture2D br = LoadTexture("resources/br.png");

 while(WindowShouldClose()==false)
 {

bool capture=false;
if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
{
Vector2 pos=GetMousePosition();
int col=(pos.x-margin)/tile;
int row=(pos.y-margin)/tile;


if(selected==-1 && mate!=true)
{
    for(int i=0;i<32;i++)
    {

    if(piece[i].alive==true && piece[i].row==row && piece[i].col==col && piece[i].colour==flag )
    {
        selected=i;
        break;
    }
}

    
}
else
{//capturing conditions
    for(int i=0;i<32;i++)
    {
        if(piece[i].row==row && piece[i].col==col && piece[i].alive==true)
        {
        if(piece[i].colour==piece[selected].colour)
        {
          selected=-1;
    
        }
        else
        if(piece[selected].type==pawn)
        {
        if(CanCapture(piece[i],piece[selected])==true)
        {piece[i].alive=false;
            capture=true;
        }
        else
        selected=-1;
        }
        else
        if(IsLegal(piece[selected],piece[i].row,piece[i].col,piece)==true && IsCheck(piece,piece[selected].colour)==false)
        {
            piece[i].alive=false;
            capture=true;
        }
        else
        selected=-1;
        

    }
}
//moving

if(selected!=-1)
{ 
    if(row<8 && col<8)
    {
    if(IsLegal(piece[selected],row,col,piece)==true || capture==true)
    {
        bool MoveSuccessful=true;
        int tempr= piece[selected].row;
        int tempc=piece[selected].col;
        piece[selected].row = row;
        piece[selected].col = col;
          if(IsCheck(piece,flag)==true)
            {
            
              MoveSuccessful=false;
              piece[selected].row = tempr;
              piece[selected].col = tempc;
              if(IsCheckmate(piece,flag)==true)
                mate=true;
            }

        if(MoveSuccessful==true)
        {
        if(piece[selected].colour=='w')
        flag='b';
        else 
        flag='w';
        if(IsCheckmate(piece,flag)==true)
              {  mate=true;
                    for(int i=0;i<32;i++)
                    {
                    if(piece[i].type==king && piece[i].colour==flag && piece[i].alive==true)
                      {
                        mateidx=i;
                        break;
                      }
                    }

              }
        }
    }
    selected = -1;
   }
   else 
   selected=-1;
}
}
}


//drawing
BeginDrawing();
ClearBackground(green);
for(int row=0;row<8;row++)
{
    for(int col=0;col<8;col++)
    {
        if((row+col)%2==0)
        b=WHITE;
        else
        b=BLACK;

        DrawRectangle(margin+col*tile,margin+row*tile,tile,tile,b);
    }
}
    int i=97;
   for(int row=0;row<8;row++)
   {
    DrawText(TextFormat("%d",8-row),margin-40,margin+tile/2+tile*row,40,WHITE);
    DrawText(TextFormat("%c",i++),margin+tile/2+tile*row,margin-50,40,WHITE);
   } 

   for(int i=0;i<32;i++)
   {
if(piece[i].alive==true)
{
x=margin+piece[i].col*tile+10;
y=margin+piece[i].row*tile+10;
switch (piece[i].type)
{
case pawn:
    DrawTexture(piece[i].colour == 'w' ? wp : bp, x, y, WHITE);
    break;

case rook:
    DrawTexture(piece[i].colour == 'w' ? wr : br, x, y, WHITE);
    break;

case horse:
    DrawTexture(piece[i].colour == 'w' ? wn : bn, x, y, WHITE);
    break;

case bishop:
    DrawTexture(piece[i].colour == 'w' ? wb : bb, x, y, WHITE);
    break;

case queen:
    DrawTexture(piece[i].colour == 'w' ? wq : bq, x, y, WHITE);
    break;

case king:
    DrawTexture(piece[i].colour == 'w' ? wk : bk, x, y, WHITE);
    break;
}

}

   }
if(selected!=-1)
DrawRectangleLinesEx(Rectangle{margin+piece[selected].col*tile,margin+piece[selected].row*tile ,tile,tile},10,GREEN); 
if(mate==true)
DrawRectangleLinesEx(Rectangle{margin+piece[mateidx].col*tile,margin+piece[mateidx].row*tile ,tile,tile},10,RED); 


EndDrawing();

 }
 CloseWindow();
 return 0;

}