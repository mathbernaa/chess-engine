Week 1
We discused the basic structure of the engine (board, pieces, coord).
Implemented the board.h structure and the full board constructor to initialize the board. Wrote the first legal-moves prototype, then realized we must link board and pieces.

Week 2:
Implemented square_is_attacked() to check if our king is attacked.
Added make_move() and undo_move() with UndoInfo to simulate and revert moves.
Implemented get_history_and_move_files(), read_history_file_updating_board(), and play() to read history and execute moves. Updated all_possible_moves(): generate pseudo-legal moves, simulate, check self-check, undo, return only legal moves that do not induce check.

Week 3: 
Worked on possible moves and started to play randomly. Implemented promotion function.Spent a lot of time debugging promotion issues because promoted pieces were generating illegal moves and inconsistent board state. We were promoting to the same piece if we promote from the same place( added counter). 

Week 4: 
Implemented  undo_move for castling + en passant + promotion. Added alpha-beta pruning. Adjusted logic around move counts / undo/make consistency.
Worked on debugging the illegal moves: we weren't updating the rook position during castling so I fixed square attacked. Also simplified read_history_file_updating_board to reduce complexity.

Week 5: 
Worked on adding an opening book using Polyglot. Implemented the Polyglot hash, loaded the book, and decoded opening moves so the engine can play them. Debugged the integration so opening moves are used correctly at the start of the game. Our bot is now playing but timing out so focused on making the engine tournament-safe. Added timeout handling and ensured the engine always returns a move if the search runs out of time.



