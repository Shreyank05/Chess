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