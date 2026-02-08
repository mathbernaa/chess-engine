saturday 29/11:

started on the project - implemented legal moves for knight, implemented translation functions from (i,  j) to chess coords and switched to vector<Coords>

wednesday 03/12:
added gitignore to project to stop committing build, work on restructuring logic: giving individual pieces access to the board in order to make the computation of legal moves easier, work on reimplementing knight legal moves 

thursday 04/12:
worked on move - undo functions for simulating openent moves - general debugging on why we weren't writing anything to move.txt
worked on all_possible_moves()

Week 2:
changed all return types of legal moves for all pieces to vector of moves (to deal with promotion later on), implemented promotion and made corresponding changes to piece.cpp, piece.h and all_possible_moves func.
started working on simulating our games (bot plays against itself), fixed small bug in square_attacked func that was not detecting black pawn attacking king, fix rook and queen not being ableto move + king not being able to move bug

Week 3:
general cleaning up of code/debugging issues with promotion. wrote preliminary negamax algorithm to move away from random moves. added en passant checks in make and undo moves (we weren't updating the last_move board when simulating moves causing segmentation faults)

Week 4:
added move ordering and quienscense search to better the alpha beta pruning. add parameters to order moves to stay consistent with TT hashing by zobrist 

Week 5/6? :
fix quiescnse search that was not taking into account us being in check, added killer moves (switch most logic to ply instead of depth) to better ordering moves.