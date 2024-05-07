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
`update ORI DST PROM`: informs the engine a move has been made from `ORI` to `DST`, with optional (`0`) `PROM` field for promotions.
`ponder`: gives permission to start thinking.
`isover`: asks if the game has concluded.
`hold`: sends request to ignore further inputs until specified.
`open`: sends request to stop the hold.
`yesquit`: accepts request to kill process and kills process.
`noquit`: denies request to kill process.
`quit`: sends request to prepare for killing the process.

## Protocol Responses

`ocpok`: responds to initialisation request.
`boardok`: completed board initialisation.
`assignok`: completed colour assigning.
`started`: confirms game has started and thinking is active.
`updateok`: has received move update.
`ponderstart`: confirmation the process has started thinking.
`bestmove ORI DST PROM`: submits a move from `ORI` to `DST` with optional (`0`) `PROM` field for promotions.
`overyes RES TYPE`: confirms the game has reached result `RES` as a result of `TYPE` (`CHECKMATE`, `STALEMATE`, `INSUFF_MATERIAL`, `MOV_75`).
`overno`: confirms the game is ongoing.
`holdok`: confirming the process is on hold.
`openok`: confirming the process has left hold.
`canquit`: sent as request to kill process.
`quitok`: sent after process kill request.

> As repetition and player times are not supported, `TIMEOUT`, `REP_5`, and similar have not been added.