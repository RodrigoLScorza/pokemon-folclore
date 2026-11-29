@ Pokémon: Folclore — Cidade Jaci: cidade da lua; ginásio 8 (Dragão, Cauã).

FolcloreCidadeJaci_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreCidadeJaci_OnTransition
	.byte 0

FolcloreCidadeJaci_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	end

FolcloreCidadeJaci_EventScript_Placa::
	msgbox FolcloreCidadeJaci_Text_Placa, MSGBOX_SIGN
	end

FolcloreCidadeJaci_Text_Placa:
	.string "CIDADE JACI\p"
	.string "A cidade onde a lua mora.$"

FolcloreCidadeJaci_EventScript_PlacaGinasio::
	msgbox FolcloreCidadeJaci_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreCidadeJaci_Text_PlacaGinasio:
	.string "GINÁSIO POKÉMON DE JACI\p"
	.string "Líder: CAUÃ, o domador de\n"
	.string "dragões!$"

FolcloreCidadeJaci_EventScript_Contadora::
	msgbox FolcloreCidadeJaci_Text_Contadora, MSGBOX_NPC
	end

FolcloreCidadeJaci_Text_Contadora:
	.string "Senta, que eu te conto da\n"
	.string "COBRA GRANDE.\p"
	.string "Uma serpente tão grande que,\n"
	.string "quando se mexe, o rio muda de\l"
	.string "lugar.\p"
	.string "E JACI, a lua, e GUARACI, o\n"
	.string "sol, brigam no céu desde o\l"
	.string "começo do mundo...\p"
	.string "Depois da LIGA, quem sabe você\n"
	.string "não vê algum deles?$"

FolcloreCidadeJaci_EventScript_Guarda::
	msgbox FolcloreCidadeJaci_Text_Guarda, MSGBOX_NPC
	end

FolcloreCidadeJaci_Text_Guarda:
	.string "O rio pro SANTUÁRIO DA IARA\n"
	.string "está cheio de barcos\l"
	.string "estranhos.\p"
	.string "Só deixo passar quem tem as\n"
	.string "oito insígnias!$"

FolcloreCidadeJaci_EventScript_Menino::
	msgbox FolcloreCidadeJaci_Text_Menino, MSGBOX_NPC
	end

FolcloreCidadeJaci_Text_Menino:
	.string "Meu sonho é ter um dragão\n"
	.string "igual aos do CAUÃ!$"

FolcloreCidadeJaci_EventScript_Caio::
	lockall
	applymovement LOCALID_FOLCLORE_CAIO_JACI, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	msgbox FolcloreCidadeJaci_Text_CaioIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TREECKO, FolcloreCidadeJaci_Text_CaioDerrota
	msgbox FolcloreCidadeJaci_Text_CaioDepois, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_CAIO_JACI
	setflag FLAG_HIDE_FOLCLORE_CAIO_JACI
	setvar VAR_FOLCLORE_CAIO, 4
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	releaseall
	end

FolcloreCidadeJaci_EventScript_CaioFala::
	msgbox FolcloreCidadeJaci_Text_CaioIntro, MSGBOX_NPC
	end

FolcloreCidadeJaci_Text_CaioIntro:
	.string "CAIO: {PLAYER}! Escuta: a DRA.\n"
	.string "JACIRA descobriu quem é o\l"
	.string "espião do CORPO-SECO na\l"
	.string "SCORZA!\p"
	.string "Era o OTÁVIO, do laboratório.\n"
	.string "Ele passava tudo pro DOUTOR\l"
	.string "VAZ!\p"
	.string "O VAZ está indo pro SANTUÁRIO\n"
	.string "DA IARA. Mas antes... uma\l"
	.string "batalha, pra ver se você está\l"
	.string "pronto!$"

FolcloreCidadeJaci_Text_CaioDerrota:
	.string "Você está pronto. Mais que eu.$"

FolcloreCidadeJaci_Text_CaioDepois:
	.string "CAIO: Vai lá. Eu cuido do\n"
	.string "pessoal da cidade.\p"
	.string "E depois a gente se encontra\n"
	.string "no caminho da LIGA!$"
