

# Chess clone
Major project of the DSA internship at TechnGlobal Pvt. Ltd for the chess AI using minimax (negamax in this case) and alpha-beta pruning.(Check "docs" for demo video and screenshots )

OVERVIEW
The game has different entities such as BOARD, PIECE, RULES, MOVES and COMPUTER. The chess board is 8x8 grid represented using 1D flat array of 64 squares({rows,cols} => row*8+col).

FEATURES
1) Complete Chess ruleset including castling, pawn promotion and en passant.
2) Computer opponent algorithm utilizing Negamax enhanced using Alpha-Beta pruning.
3) Two game modes - Against computer or local two player  
4) SFML based animated output rendering.
5) Initial board state -> <br>rnbqkbnr<br>
               pppppppp<br>
               ........<br>
               ........<br>
               ........<br>
               ........<br>
               PPPPPPPP<br>
               RNBQKBNR

Chess_clone/<br>
├── docs/<br>
&nbsp;|&nbsp;&nbsp;    ├── screenshots<br>
&nbsp;|&nbsp;&nbsp;    └── DEMO VIDEO<br>
├── src/<br>
&nbsp;│&nbsp;&nbsp;    ├── board.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── board.h<br>
&nbsp;│&nbsp;&nbsp;    ├── computer.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── computer.h<br>
&nbsp;│&nbsp;&nbsp;    ├── game.h<br>
&nbsp;│&nbsp;&nbsp;    ├── game.h<br>
&nbsp;│&nbsp;&nbsp;    ├── main.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── move.h<br>
&nbsp;│&nbsp;&nbsp;    ├── movegen.cpp<br>
&nbsp;|&nbsp;&nbsp;    ├── movegen.h<br>
&nbsp;│&nbsp;&nbsp;    ├── piece.h<br>
&nbsp;│&nbsp;&nbsp;    ├── rules.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── rules.h<br>
&nbsp;│&nbsp;&nbsp;    ├── ui.cpp<br>
&nbsp;|&nbsp;&nbsp;    └── ui.h<br>
├── tests/<br>
&nbsp;│&nbsp;&nbsp;    ├── test_board.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── test_comp.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── test_game.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── test_legal.cpp<br>
&nbsp;│&nbsp;&nbsp;    ├── test_moves.cpp<br>
&nbsp;|&nbsp;&nbsp;    └── test_special.cpp<br>
&nbsp;├── .gitignore<br>
&nbsp;├── CMakeLists.txt<br>
&nbsp;└── README.md<br>

TECHNOLOGY USED
1) Language :- C++
2) Build :- CMake
3) Editor :- VS Code
4) Unit Testing :- Catch2
5) Version Control :- Github
6) Animation Visualization :- SFML(Simple and Fast Multimedia Library)

BUILD AND RUN
From the project root :build\chess.exe


Key===>Action<br>
1===>Sets difficulty level at 1<br>
2===>Sets difficulty level at 2<br>
3===>Sets difficulty level at 3<br>
M===>Changes game mode to Nultiplayer<br>
R===>Resets the board to start<br>
ESC===>Closes the window(QUIT)<br>


WORKING
1) Board - An array of 64 squares, where index = row × 8 + column. Row 0 is Black's side and Row 6 is White's side. A square holds a small value with a piece type and a colour, so a copy of the whole board is cheap.

2) Moves - Knights and kings use tables of fixed jumps. Rooks, bishops and queens slide until the edge or a piece. Pawns have their own rules(single and double square movemenst). This gives the pseudo-legal moves, which ignore king safety.

3) Legal moves - A move is legal if, after it is made on a copy of the board, no enemy move can capture the mover's king. This also handles pins and moves into check.

4) Special moves - Promotion gives four moves and En passant uses the square skipped by a two-square pawn push, which the board remembers for one turn. Secondly, Castling uses the castling rights and requires empty squares between king and rook and no attacked squares for the king.

5) Game - The Game class owns the position, history and status and offers tryMove. The rules sit behind a ChessRules interface (Strategy pattern).

6) Computer player - The evaluation counts material (pawn 100, knight 320, bishop 330, rook 500, queen 900) and adds small bonuses for central knights and bishops and advanced pawns. The search is negamax: the score of a move is the negative of the best score the opponent can reach afterwards. Alpha-beta pruning skips moves that cannot change the result, and captures of valuable pieces are tried first so that more is skipped. Checkmate is scored as a large negative value adjusted by the distance from the root, so quicker mates are preferred.


COMPLEXITY

$b$ = branching factor ($\approx 35$ in standard chess) ; $d$ = search depth

Part--------------------| Time------------------ | <br>
Move Generation---------| constant(64 squares) | <br>
Negamax (Unpruned)------| O(b^d)-------------- | <br>
Alpha-Beta (Best Case)--| O(b^{d/2})---------- | <br>
Board Evaluation--------| O(1)---------------- | <br>


TERMINAL OUTPUT

Computer played b8c6 (depth 4, 86 ms)
Computer played e7e6 (depth 4, 137 ms)
Computer played c6d4 (depth 4, 45 ms)
Computer played f8b4 (depth 4, 44 ms)
Computer played d4f3 (depth 4, 42 ms)
Computer played b4d6 (depth 4, 80 ms)
Computer played a7a5 (depth 4, 126 ms)



LIMITATIONS

1) A pawn promotes to a queen in the window, although the rules engine supports all four pieces.
2) The window pauses briefly while the computer thinks.
3) The piece symbols use a Windows system font.
4) There is no network play.

FUTURE WORK
1) A choice of piece when promoting.

2) Network play. The options considered are direct connection with SFML sockets, a relay server, or a hosted backend with login. SFML's HTTP class does not support HTTPS, so a hosted service would need another library.

3) A stronger computer: iterative deepening, a transposition table, quiescence search and a separate thread for the search.

4) Accounts, scores and matchmaking, a list of the moves played and an undo function.

AUTHOR

Vipin Kumar - DSA Internship at TechnGlobal Pvt. Ltd.