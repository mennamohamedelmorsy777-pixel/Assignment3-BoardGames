# include "5 x 5 TicTacToe_Game.h"
# include <limits>

namespace bgf
{
FiveByFiveTicTacToeBoard::FiveByFiveTicTacToeBoard():Board<char>(Grid_Size ,Grid_Size ,Blank) {}
bool FiveByFiveTicTacToeBoard::update_board(const Move<char>& move)
{
 if(n_moves >= Max_Move)
 {
    return false;
 }

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(symbol != 'X' && symbol != 'O')
    {
        return false;
    } 
if ( !in_bounds(x,y) || board[x][y] != Blank){
    return false;
}

board[x][y] = symbol;
++n_moves;
return true;
 }   

 bool  FiveByFiveTicTacToeBoard::undo_move( const Move<char>& move)
 {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
if(!in_bounds(x,y) || board[x][y] != symbol || symbol == Blank)
{
    return false;
}
board[x][y]=Blank;
--n_moves;
return true;
 }
 int FiveByFiveTicTacToeBoard::count_three_in_a_row(char symbol)const
 {
   int count=0;
   for(int i=0 ; i<Grid_Size;  ++i)
   {
    for(int j=0 ; j<=Grid_Size-3; ++j)
    {
       if(board[i][j]==symbol && board[i][j+1]==symbol &&
        board[i][j+2]==symbol)
        {++count;}
    }
   }
for(int j=0 ; j<Grid_Size; ++j)
   {
    for(int i=0 ; i<=Grid_Size-3 ; ++i)
    {
       if(board[i][j]==symbol && board[i+1][j]==symbol &&
        board[i+2][j]==symbol)
        {++count;}
    }
   }
   for(int i=0 ; i<=Grid_Size-3; ++i)
   {
    for(int j=0 ; j<=Grid_Size-3; ++j)
    {
        if (board[i][j]==symbol && board[i+1][j+1]==symbol &&
        board[i+2][j+2]==symbol)
        {++count;}
    }
   }
    for(int i=0 ; i<=Grid_Size-3; ++i)
   {
    for(int j=2 ; j<Grid_Size; ++j)
    {
        if(board[i][j]==symbol && board[i+1][j-1]==symbol &&
        board[i+2][j-2]==symbol)
        {++count;}
    }
   }
   return count;
 }
 int FiveByFiveTicTacToeBoard::get_score(char symbol) const
 {
   return count_three_in_a_row(symbol);
 }
 bool FiveByFiveTicTacToeBoard::is_win(const Player<char>& player) const
{
  if(n_moves < Max_Move)
  {
    return false;
  } 
  char my_sym = player.get_symbol();
  char opp_sym = (my_sym == 'X') ? 'O':'X';
  return count_three_in_a_row(my_sym)> count_three_in_a_row(opp_sym); 
}
 bool FiveByFiveTicTacToeBoard::is_lose(const Player<char>& player) const
{
  if(n_moves < Max_Move)
  {
    return false;
  } 
  char my_sym = player.get_symbol();
  char opp_sym = (my_sym == 'X') ? 'O':'X';
  return count_three_in_a_row(my_sym) < count_three_in_a_row(opp_sym); 
}
bool FiveByFiveTicTacToeBoard::is_draw(const Player<char>& player) const
{
  if(n_moves < Max_Move)
  {
    return false;
  } 
  char my_sym = player.get_symbol();
  char opp_sym = (my_sym == 'X') ? 'O':'X';
  return count_three_in_a_row(my_sym) == count_three_in_a_row(opp_sym); 
}
bool FiveByFiveTicTacToeBoard::game_is_over(const Player<char>& player) const
{
  return (n_moves >= Max_Move) || is_win(player) || is_draw(player);
}

std::vector<Move<char>> FiveByFiveTicTacToeBoard::get_valid_moves(char symbol) const
{
std::vector<Move<char>> valid_moves;
if (n_moves >= Max_Move || (symbol !='X' && symbol !='O'))
{
    return valid_moves;
 } 
 for(int i=0; i< Grid_Size; ++i)
 {
    for( int j=0 ; j<Grid_Size; ++j)
    {
        if(board[i][j]== Blank)
        {
        valid_moves.emplace_back(i,j,symbol);
        }
    }
 }
 return valid_moves;
}
std::array<std::shared_ptr<Player<char>>,2> FiveByFiveConsoleUI::setup_players() 
{
    const std::string name1 = prompt_player_name("Player 1 (X) ");
    auto P1 = std::make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN) ;
     const std::string name2 = prompt_player_name("Player 2 (O) ");
     auto P2 = std::make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN) ;
     return {P1 , P2};
}  
std::optional<Move<char>> FiveByFiveConsoleUI::get_human_move(const Player<char>& player)
{
    display_message(
        std :: string("(") + player.get_symbol() + ") - enter row and col (0 to 4):"
    );
int row , col;
if(!(std::cin>>row>>col))
{
    std::cin.clear();
    std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n');
    return std::nullopt;
}
if(row<0 || row>=5 || col<0 || col>=5){
    return std::nullopt;
}
return Move<char>( row , col , player.get_symbol());
}
FiveByFiveSmartAI::FiveByFiveSmartAI(std::string name, char symbol, int depth)
    : Player<char>(std::move(name), symbol, PlayerType::AI), max_depth(depth)
{
}

int FiveByFiveSmartAI::evaluate_board(const FiveByFiveTicTacToeBoard& board, char ai_sym, char opp_sym, int depth) const
{
    int ai_score = board.get_score(ai_sym);
    int opp_score = board.get_score(opp_sym);

    if (board.get_n_moves() >= 24)
    {
        if (ai_score > opp_score) return 10000 + (ai_score - opp_score) * 500 + depth * 10;
        if (opp_score > ai_score) return -10000 - (opp_score - ai_score) * 500 - depth * 10;
        return 0;
    }

    int score = (ai_score - opp_score) * 500;

    auto eval_window = [&](char a, char b, char c)
    {
        int ai_cnt = (a == ai_sym) + (b == ai_sym) + (c == ai_sym);
        int opp_cnt = (a == opp_sym) + (b == opp_sym) + (c == opp_sym);
        int blank_cnt = (a == ' ') + (b == ' ') + (c == ' ');

        if (ai_cnt == 2 && blank_cnt == 1) score += 80;
        if (opp_cnt == 2 && blank_cnt == 1) score -= 95;
    };

    for (int i = 0; i < 5; ++i)
    {
        for (int j = 0; j <= 2; ++j)
        {
            eval_window(board.get_cell(i, j), board.get_cell(i, j + 1), board.get_cell(i, j + 2));
        }
    }

    for (int j = 0; j < 5; ++j)
    {
        for (int i = 0; i <= 2; ++i)
        {
            eval_window(board.get_cell(i, j), board.get_cell(i + 1, j), board.get_cell(i + 2, j));
        }
    }

    for (int i = 0; i <= 2; ++i)
    {
        for (int j = 0; j <= 2; ++j)
        {
            eval_window(board.get_cell(i, j), board.get_cell(i + 1, j + 1), board.get_cell(i + 2, j + 2));
        }
    }

    for (int i = 0; i <= 2; ++i)
    {
        for (int j = 2; j < 5; ++j)
        {
            eval_window(board.get_cell(i, j), board.get_cell(i + 1, j - 1), board.get_cell(i + 2, j - 2));
        }
    }

    if (board.get_cell(2, 2) == ai_sym) score += 20;
    else if (board.get_cell(2, 2) == opp_sym) score -= 20;

    return score + depth * 5;
}

int FiveByFiveSmartAI::minimax(FiveByFiveTicTacToeBoard& board, int depth, bool is_maximizing, char ai_sym, char opp_sym)
{
    if (depth == 0 || board.get_n_moves() >= 24)
    {
        return evaluate_board(board, ai_sym, opp_sym, depth);
    }

    char active_sym = is_maximizing ? ai_sym : opp_sym;
    std::vector<Move<char>> moves = board.get_valid_moves(active_sym);
    if (moves.empty())
    {
        return evaluate_board(board, ai_sym, opp_sym, depth);
    }

    if (is_maximizing)
    {
        int best = -10000000;
        for (const auto& mv : moves)
        {
            if (!board.update_board(mv)) continue;
            int val = minimax(board, depth - 1, false, ai_sym, opp_sym);
            board.undo_move(mv);
            if (val > best) best = val;
        }
        return best;
    }
    else
    {
        int best = 10000000;
        for (const auto& mv : moves)
        {
            if (!board.update_board(mv)) continue;
            int val = minimax(board, depth - 1, true, ai_sym, opp_sym);
            board.undo_move(mv);
            if (val < best) best = val;
        }
        return best;
    }
}

std::optional<Move<char>> FiveByFiveSmartAI::choose_move()
{
    const Board<char>* base_ptr = this->get_board_ptr();
    auto* board = dynamic_cast<FiveByFiveTicTacToeBoard*>(const_cast<Board<char>*>(base_ptr));
    if (!board)
    {
        return std::nullopt;
    }

    char ai_sym = this->get_symbol();
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    std::vector<Move<char>> moves = board->get_valid_moves(ai_sym);
    if (moves.empty())
    {
        return std::nullopt;
    }

    int best_score = -100000000;
    Move<char> best_move = moves[0];

    for (const auto& mv : moves)
    {
        if (!board->update_board(mv)) continue;
        int score = minimax(*board, std::max(1, max_depth), false, ai_sym, opp_sym);
        board->undo_move(mv);

        if (score > best_score)
        {
            best_score = score;
            best_move = mv;
        }
    }

    return best_move;
}
}