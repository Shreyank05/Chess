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
                        if(col==p.col+2 && row==p.row)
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
                        else if(col==p.col-2 && row==p.row)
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