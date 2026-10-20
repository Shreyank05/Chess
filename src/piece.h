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