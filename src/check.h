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
