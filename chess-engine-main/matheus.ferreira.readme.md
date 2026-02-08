MATHEUS'TEXT FILE: 
added the function to get the valid moves from the queen, the bishop, and the king;
implemented Cmake in our program to compile and run it;
added the function to return a movement, and also altered the general overview of board creating a move structure and creating a function that gives the valid moves for all the pieces currently on the board
assisted with the square is attacked function 
created the all_possible_moves function after it was changed by another person to see if there is a self induced check
created and added the castling_moves that checks whether we have a check available or not, and in case we have adds it to the possible moves vector, for this i also added the class piece type so we can check the type of the piece more efficiently.
Fixed dealing with castling, now we are changing the position of the rook in make_move when do the castling, so our internal board considers the rook in the f or d squares after castling and not staying in the starting squares a or h.
Started implementing zobrist hashing in our engine, first created the zobrist files (cpp and h)with splitmix64 for us to generate a random 64bit number more efficiently in which we associate this number to our given position.
Wrote recompute hash for us to compute the hash of the new position obtained when we make a move. such function will be used in make_move.
Then started using the zobrist hashing in the make_move function and quickly changed the undo_move function for us to restore the hash of the previous position when we undo the move. 
Finished implement the zobrist hashing in the search.cpp with the transposition table, that we use the zobrist hashing to check wether we seen  a node previously or not, this will help with the depth of our chess-engine as it will cut out nodes if we seen them previously saving us time, so we wont have to evaluate again over the same position.
fixed the en_passant indicator for the zobrist hashing, now with a function that checks if an en_passant is possible, considering if there is a pawn of our bot that can capture the other player pawn in an en_passant movement.
added a function that changes the depth of the bot, based on the amount of pieces in the board and in the amount of possible moves in it.
TODO: timeout function, repetition detector function.
