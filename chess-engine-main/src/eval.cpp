#include "eval.h"

bool is_passed_pawn(coord pos, board_t* board, bool color){
    if (color){
        for (const pawn_t& pawn : board->blackPawns){
            if (pawn.get_alive()){
                coord pos_op = pawn.get_position();
                if (pos_op.i < pos.i){
                    if (pos_op.j == pos.j-1 || pos_op.j == pos.j || pos_op.j == pos.j+1){return false;}
                }
            }
        }
    } else {
        for (const pawn_t& pawn : board->whitePawns){
            if (pawn.get_alive()){
                coord pos_op = pawn.get_position();
                if (pos_op.i > pos.i){
                    if (pos_op.j == pos.j-1 || pos_op.j == pos.j || pos_op.j == pos.j+1){return false;}
                }
            }
        }
    }
    return true;
}

int evaluate(board_t* board){
    
    int middle_score = 0;
    int end_score = 0;

    int pawns_per_column_white[8] = {0, 0, 0, 0, 0, 0, 0, 0}; // for doubled pawns
    int pawns_per_column_black[8] = {0, 0, 0, 0, 0, 0, 0, 0}; 

    // phase calculations
    int total_phase = phase::PAWN*16 + phase::KNIGHT*4 + phase::BISHOP*4 + phase::ROOK*4 + phase::QUEEN*2;
    int phase = total_phase;
    phase -= phase::PAWN*board->counts[1][0];
    phase -= phase::KNIGHT*board->counts[1][1];
    phase -= phase::BISHOP*board->counts[1][2];
    phase -= phase::ROOK*board->counts[1][3];
    phase -= phase::QUEEN*board->counts[1][4];
    phase -= phase::PAWN*board->counts[0][0];
    phase -= phase::KNIGHT*board->counts[0][1];
    phase -= phase::BISHOP*board->counts[0][2];
    phase -= phase::ROOK*board->counts[0][3];
    phase -= phase::QUEEN*board->counts[0][4];
    phase = (phase * 256 + (total_phase / 2)) / total_phase;
    // phase clamps
    if (phase < 0){ phase = 0;}
    if (phase > 256){phase = 256;}

    // material score from piece counts
    middle_score += board->counts[1][0]*values::PAWN;
    middle_score += board->counts[1][1]*values::KNIGHT;
    middle_score += board->counts[1][2]*values::BISHOP;
    middle_score += board->counts[1][3]*values::ROOK;
    middle_score += board->counts[1][4]*values::QUEEN;
    middle_score -= board->counts[0][0]*values::PAWN;
    middle_score -= board->counts[0][1]*values::KNIGHT;
    middle_score -= board->counts[0][2]*values::BISHOP;
    middle_score -= board->counts[0][3]*values::ROOK;
    middle_score -= board->counts[0][4]*values::QUEEN;
    
    end_score += board->counts[1][0]*values::PAWN;
    end_score += board->counts[1][1]*values::KNIGHT;
    end_score += board->counts[1][2]*values::BISHOP;
    end_score += board->counts[1][3]*values::ROOK;
    end_score += board->counts[1][4]*values::QUEEN;
    end_score -= board->counts[0][0]*values::PAWN;
    end_score -= board->counts[0][1]*values::KNIGHT;
    end_score -= board->counts[0][2]*values::BISHOP;
    end_score -= board->counts[0][3]*values::ROOK;
    end_score -= board->counts[0][4]*values::QUEEN;

    // piece square tables + passed pawns + doubled pawns

    // white pieces
    for (const pawn_t& pawn : board->whitePawns){
        if (pawn.get_alive()){
            coord pos = pawn.get_position();
            middle_score += tables::PAWN[pos.i][pos.j];
            end_score += tables::PAWN[pos.i][pos.j];
            // passed pawns
            if (is_passed_pawn(pos, board, true)){
                middle_score += pawn_struct::PASSED_MG[6-pos.i];
                end_score += pawn_struct::PASSED_EG[6-pos.i];
            }
            // doubled pawns
            pawns_per_column_white[pos.j] += 1;
        }
    }
    for (const knight_t& knight : board->whiteKnights){
        if (knight.get_alive()){
            middle_score += tables::KNIGHT[knight.get_position().i][knight.get_position().j];
            end_score += tables::KNIGHT[knight.get_position().i][knight.get_position().j];
        }
    }
    for (const bishop_t& bishop : board->whiteBishops){
        if (bishop.get_alive()){
            middle_score += tables::BISHOP[bishop.get_position().i][bishop.get_position().j];
            end_score += tables::BISHOP[bishop.get_position().i][bishop.get_position().j];
        }
    }
    for (const rook_t& rook : board->whiteRooks){
        if (rook.get_alive()){
            middle_score += tables::ROOK[rook.get_position().i][rook.get_position().j];
            end_score += tables::ROOK[rook.get_position().i][rook.get_position().j];
        }
    }
    if (board->whiteQueen[0].get_alive()){
        middle_score += tables::QUEEN[board->whiteQueen[0].get_position().i][board->whiteQueen[0].get_position().j];
        end_score += tables::QUEEN[board->whiteQueen[0].get_position().i][board->whiteQueen[0].get_position().j];
    }
    if (board->whiteKing[0].get_alive()){
        middle_score += tables::KING_MIDDLE[board->whiteKing[0].get_position().i][board->whiteKing[0].get_position().j];
        end_score += tables::KING_END[board->whiteKing[0].get_position().i][board->whiteKing[0].get_position().j];
    }
    // white promotion pieces
    if (board->white_promotions_count != 0){
        for (const knight_t& knight_p : board->whiteKnightsPromotion){
            if (knight_p.get_alive()){
                middle_score += tables::KNIGHT[knight_p.get_position().i][knight_p.get_position().j];
                end_score += tables::KNIGHT[knight_p.get_position().i][knight_p.get_position().j];
            }
        }
        for (const bishop_t& bishop_p : board->whiteBishopsPromotion){
            if (bishop_p.get_alive()){
                middle_score += tables::BISHOP[bishop_p.get_position().i][bishop_p.get_position().j];
                end_score += tables::BISHOP[bishop_p.get_position().i][bishop_p.get_position().j];
            }
        }
        for (const rook_t& rook_p : board->whiteRooksPromotion){
            if (rook_p.get_alive()){
                middle_score += tables::ROOK[rook_p.get_position().i][rook_p.get_position().j];
                end_score += tables::ROOK[rook_p.get_position().i][rook_p.get_position().j];
            }
        }
        for (const queen_t& queen_p : board->whiteQueensPromotion){
            if (queen_p.get_alive()){
                middle_score += tables::QUEEN[queen_p.get_position().i][queen_p.get_position().j];
                end_score += tables::QUEEN[queen_p.get_position().i][queen_p.get_position().j];
            }
        }
    }

    // black pieces
    for (const pawn_t& pawn : board->blackPawns){
        if (pawn.get_alive()){
            coord pos = pawn.get_position();
            middle_score -= tables::PAWN[7 - pos.i][pos.j];
            end_score -= tables::PAWN[7 - pos.i][pos.j];
            // passed pawns
            if (is_passed_pawn(pos, board, false)){
                middle_score -= pawn_struct::PASSED_MG[pos.i-1];
                end_score -= pawn_struct::PASSED_EG[pos.i-1];
            }
            // doubled pawns
            pawns_per_column_black[pos.j] += 1;
        }
    }
    for (const knight_t& knight : board->blackKnights){
        if (knight.get_alive()){
            middle_score -= tables::KNIGHT[7 - knight.get_position().i][knight.get_position().j];
            end_score -= tables::KNIGHT[7 - knight.get_position().i][knight.get_position().j];
        }
    }
    for (const bishop_t& bishop : board->blackBishops){
        if (bishop.get_alive()){
            middle_score -= tables::BISHOP[7 - bishop.get_position().i][bishop.get_position().j];
            end_score -= tables::BISHOP[7 - bishop.get_position().i][bishop.get_position().j];
        }
    }
    for (const rook_t& rook : board->blackRooks){
        if (rook.get_alive()){
            middle_score -= tables::ROOK[7 - rook.get_position().i][rook.get_position().j];
            end_score -= tables::ROOK[7 - rook.get_position().i][rook.get_position().j];
        }
    }
    if (board->blackQueen[0].get_alive()){
        middle_score -= tables::QUEEN[7 - board->blackQueen[0].get_position().i][board->blackQueen[0].get_position().j];
        end_score -= tables::QUEEN[7 - board->blackQueen[0].get_position().i][board->blackQueen[0].get_position().j];
    }
    if (board->blackKing[0].get_alive()){
        middle_score -= tables::KING_MIDDLE[7 - board->blackKing[0].get_position().i][board->blackKing[0].get_position().j];
        end_score -= tables::KING_END[7 - board->blackKing[0].get_position().i][board->blackKing[0].get_position().j];
    }
    // black promotion pieces
    if (board->black_promotions_count != 0){
        for (const knight_t& knight_p : board->blackKnightsPromotion){
            if (knight_p.get_alive()){
                middle_score -= tables::KNIGHT[7 - knight_p.get_position().i][knight_p.get_position().j];
                end_score -= tables::KNIGHT[7 - knight_p.get_position().i][knight_p.get_position().j];
            }
        }
        for (const bishop_t& bishop_p : board->blackBishopsPromotion){
            if (bishop_p.get_alive()){
                middle_score -= tables::BISHOP[7 - bishop_p.get_position().i][bishop_p.get_position().j];
                end_score -= tables::BISHOP[7 - bishop_p.get_position().i][bishop_p.get_position().j];
            }
        }
        for (const rook_t& rook_p : board->blackRooksPromotion){
            if (rook_p.get_alive()){
                middle_score -= tables::ROOK[7 - rook_p.get_position().i][rook_p.get_position().j];
                end_score -= tables::ROOK[7 - rook_p.get_position().i][rook_p.get_position().j];
            }
        }
        for (const queen_t& queen_p : board->blackQueensPromotion){
            if (queen_p.get_alive()){
                middle_score -= tables::QUEEN[7 - queen_p.get_position().i][queen_p.get_position().j];
                end_score -= tables::QUEEN[7 - queen_p.get_position().i][queen_p.get_position().j];
            }
        }
    }

    // doubled pawns scores + isolated pawns scores
    for(int i = 0; i < 8; i++){
        int extra_white = std::max<int>(0, pawns_per_column_white[i]-1);
        int extra_black = std::max<int>(0, pawns_per_column_black[i]-1);
        middle_score -= extra_white*pawn_struct::DOUBLED_MG;
        middle_score += extra_black*pawn_struct::DOUBLED_MG;
        end_score -= extra_white*pawn_struct::DOUBLED_EG;
        end_score += extra_black*pawn_struct::DOUBLED_EG;
        bool iso_white = (i == 0 && pawns_per_column_white[i] > 0 && pawns_per_column_white[1] == 0) || (i == 7 && pawns_per_column_white[i] > 0 && pawns_per_column_white[6] == 0) || (i > 0 && i < 7 && pawns_per_column_white[i] > 0 && pawns_per_column_white[i-1] == 0 && pawns_per_column_white[i+1] == 0);
        bool iso_black = (i == 0 && pawns_per_column_black[i] > 0 && pawns_per_column_black[1] == 0) || (i == 7 && pawns_per_column_black[i] > 0 && pawns_per_column_black[6] == 0) || (i > 0 && i < 7 && pawns_per_column_black[i] > 0 && pawns_per_column_black[i-1] == 0 && pawns_per_column_black[i+1] == 0);
        if (iso_white){
            middle_score -= pawns_per_column_white[i]*pawn_struct::ISO_MG;
            end_score -= pawns_per_column_white[i]*pawn_struct::ISO_EG;
        }
        if (iso_black){
            middle_score += pawns_per_column_black[i]*pawn_struct::ISO_MG;
            end_score += pawns_per_column_black[i]*pawn_struct::ISO_EG;
        }
    }
    
    // merging phase scores
    int final_score = ((middle_score * (256 - phase)) + (end_score * phase)) / 256;

    // POTENTIAL BUGS + IMPROVMENTS
    // should we include terminal cases in eval or keep them in search?
    // check if phase is actually being taken into account since king is getting stuck
    // passed pawns at promotion level?
    
    //TODO: implement pawn structure with tapered eval (basic passed pawns done)
    // isolated pawns
    //TODO: piece mobility
    //TODO: implement check detection bonuses

    //std::cout << phase << "\n";
    return final_score;
}