# Protocol Guidelines

Today, the world's top chess engines use the UCI protocol to communicate with the application they interface with.
However, the UCI protocol has long been known for its restrictive nature and its control over the choices and search methodologies of the engine it communicates with.
Hence, a separate protocol is to be used prior to an eventual integration with UCI.

## Protocol Commands

`ocp`: initialises the Osteichthyes-Chess protocol.
`boardinit[]`: initialises the board to the starting position.
`boardinit FEN`: initialises the board to the `FEN` string provided.
`assign COL`: tells the engine its colour will be `COL` (`W` or `B`).
`startpos`: tells the engine to start the game.
`update ORI DST PROM`: informs the engine a move has been made from `ORI` to `DST`, with optional (`N`) `PROM` field for promotions.
`ponder DEPTH`: gives permission to start thinking at depth `DEPTH`.
`isover`: asks if the game has concluded.
`whateval`: asks for the engine's evaluation.
`whatevalmm DEPTH`: asks for the engine's evaluation with a depth `DEPTH` minimax search.
`hold`: sends request to ignore further inputs until specified.
`open`: sends request to stop the hold.
`quit`: sends request to quit process.

## Protocol Responses

`ocpok`: responds to initialisation request.
`boardok`: completed board initialisation.
`assignok`: completed colour assigning.
`started`: confirms game has started and thinking is active.
`updateok`: has received move update.
`ponderstart`: confirmation the process has started thinking.
`bestmove ORI DST PROM`: submits a move from `ORI` to `DST` with optional (`N`) `PROM` field for promotions.
`overyes RES TYPE`: confirms the game has reached result `RES` as a result of `TYPE` (`CHECKMATE`, `STALEMATE`, `INSUFF_MATERIAL`, `MOV_75`).
`overno`: confirms the game is ongoing.
`eval EVAL`: confirms the current evaluation is the integer `EVAL`.
`evalmm EVAL`: confirms the evaluation with minimax search is the integer `EVAL`.
`holdok`: confirming the process is on hold.
`openok`: confirming the process has left hold.
`quitok`: confirming the process is ready to quit.

> As repetition and player times are not supported, `TIMEOUT`, `REP_5`, and similar have not been added.