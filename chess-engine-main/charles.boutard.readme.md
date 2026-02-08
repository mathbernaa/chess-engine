Charles Boutard - Chess Engine Project

Week 1:
Joined the gitlab and discussed structure of our program with the team.
Implemented the mutators, accessors and constructor of piece_t.
Declared and implemented the inherited pieces structures (pawn_t, knight_t, etc.).
Implemented rook and pawn get_legal_moves() method.
General debugging

Week 2:
After realising we had made a logic error with our get_legal_moves() and possible_moves() functions we decided to filter the legal moves (without king check) at the piece level. Implemented this for pawn and bishop.
Debugged get_all_legal_moves in the player.play() function, now successfully returns a move.
Minor changes to Makefile.
Implemented the en passant move for pawns, took into account initialisation of board's last_move when history is empty.

Week 3:
Cleaned up certain functions across files to improve readability and formatting, this will have to be continued throughout project.
Created the evaluation and search files to start working on the actual engine.
Implemented a first version of the evaluation function which simply adds the weights of all the pieces on the board. Had to implement an array which keep tracks of quantities of each pieces of the board object to avoid having to iterate across the board each time.
Implemented the piece square tables for the evaluation function. Had to implemet alive parameter in piece_t.
Debugged some previous code in update_board.
Adapted evaluation function piece square table logic to promoted pieces.

Week 4:
Implemented the game phase structure in the eval function using the tapered eval method. 
Made king move differently during end game through piece square table.
Debugged eval and used references instead of copies while looping through pieces to increase efficiency.

Week 5 (post break):
Implemented a basic passed pawn mechanism in the evaluation taking into account game phases.
Implemented doubled pawn scores in the evaluation.
Implemented isolated pawn scores in the evalutation.