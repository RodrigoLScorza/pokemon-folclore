@ Pokémon: Folclore — Mata Fechada: trilha pela mata entre a Rota 2 e a Rota 3, com muito mato alto.

FolcloreMataFechada_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreMataFechada_OnTransition
	.byte 0

FolcloreMataFechada_OnTransition:
	setflag FLAG_FOLCLORE_TRILHA_OK
	end

FolcloreMataFechada_EventScript_Placa::
	msgbox FolcloreMataFechada_Text_Placa, MSGBOX_SIGN
	end

FolcloreMataFechada_Text_Placa:
	.string "MATA FECHADA\p"
	.string "Leste: ROTA 2. Sul: ROTA 3.$"

FolcloreMataFechada_EventScript_Curupira::
	msgbox FolcloreMataFechada_Text_Curupira, MSGBOX_NPC
	end

FolcloreMataFechada_Text_Curupira:
	.string "Psiu! Você não me viu, tá?\p"
	.string "Sou o guardião desta mata.\n"
	.string "Meus pés virados pra trás\l"
	.string "confundem quem vem derrubar\l"
	.string "árvore.\p"
	.string "Mas você veio em paz. Siga a\n"
	.string "trilha e respeite os bichos do\l"
	.string "mato!$"

FolcloreMataFechada_EventScript_Menino::
	trainerbattle_single TRAINER_LYLE, FolcloreMataFechada_Text_MeninoIntro, FolcloreMataFechada_Text_MeninoDerrota
	msgbox FolcloreMataFechada_Text_MeninoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreMataFechada_Text_MeninoIntro:
	.string "Peguei um monte de inseto no\n"
	.string "mato! Quer ver?$"

FolcloreMataFechada_Text_MeninoDerrota:
	.string "Meus insetos fugiram!$"

FolcloreMataFechada_Text_MeninoDepois:
	.string "O mato alto daqui é cheio de\n"
	.string "Pokémon.$"

FolcloreMataFechada_EventScript_Campista::
	trainerbattle_single TRAINER_JAMES_1, FolcloreMataFechada_Text_CampistaIntro, FolcloreMataFechada_Text_CampistaDerrota
	msgbox FolcloreMataFechada_Text_CampistaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreMataFechada_Text_CampistaIntro:
	.string "Acampar na mata é o melhor\n"
	.string "treino!$"

FolcloreMataFechada_Text_CampistaDerrota:
	.string "Desmontei a barraca...$"

FolcloreMataFechada_Text_CampistaDepois:
	.string "Dizem que um menino de pés\n"
	.string "virados vive por aqui.$"

FolcloreMataFechada_EventScript_Moca::
	trainerbattle_single TRAINER_JOSE, FolcloreMataFechada_Text_MocaIntro, FolcloreMataFechada_Text_MocaDerrota
	msgbox FolcloreMataFechada_Text_MocaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreMataFechada_Text_MocaIntro:
	.string "Me perdi na mata, mas achei\n"
	.string "uma batalha!$"

FolcloreMataFechada_Text_MocaDerrota:
	.string "Ainda perdida...$"

FolcloreMataFechada_Text_MocaDepois:
	.string "A saída pra praia fica pro\n"
	.string "sul.$"

FolcloreMataFechada_EventScript_Item::
	finditem ITEM_GREAT_BALL
	end
