gText_PkmnTransferredSomeonesPC::
	.string "{STR_VAR_2} foi transferido\n"
	.string "para o PC de alguém. Ele\p"
	.string "foi colocado no BOX\n"
	.string "“{STR_VAR_1}”.$"

gText_PkmnTransferredLanettesPC::
	.string "{STR_VAR_2} foi transferido\n"
	.string "para"
#if IS_FRLG
	.string "BILL'S PC.\p"
#else
	.string "LANETTE'S PC.\p"
#endif
	.string "It was placed in \n"
	.string "BOX “{STR_VAR_1}.”$"

gText_PkmnTransferredSomeonesPCBoxFull::
	.string "O BOX “{STR_VAR_3}” no PC de\n"
	.string "alguém estava cheio.\p"
	.string "{STR_VAR_2} foi transferido\n"
	.string "para o BOX “{STR_VAR_1}”.$"

gText_PkmnTransferredLanettesPCBoxFull::
	.string "BOX “{STR_VAR_3}” on\n"
#if IS_FRLG
	.string "BILL'S PC was full.\p"
#else
	.string "LANETTE'S PC was full.\p"
#endif
	.string "{STR_VAR_2} was transferred to\n"
	.string "BOX “{STR_VAR_1}.”$"

gText_PkmnSentToPCAfterCatch::
	.string "{STR_VAR_2} foi enviado para\n"
	.string "o PC {B_PC_CREATOR_NAME}. Foi\p"
	.string "colocado no BOX\n"
	.string "“{STR_VAR_1}”.$"

gText_PlayerObtainedTheMon::
	.string "{PLAYER} obtained\n"
	.string "the {STR_VAR_1}!$"

gText_NoMoreRoomForPokemon::
	.string "Não há mais espaço para o\n"
	.string "POKéMON! As caixas do POKéMON\p"
	.string "estão cheias e não podem mais\n"
	.string "aceitar!$"

gText_NicknameThisPokemon::
	.string "Você quer dar um apelido para\n"
	.string "este {STR_VAR_1}?$"
