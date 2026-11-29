@ Pokémon: Folclore — Rota 4 (mangue): o jogador vê a Iara ferida.

FolcloreRota4_MapScripts::
	.byte 0

FolcloreRota4_EventScript_Iara::
	lockall
	playmoncry SPECIES_SUICUNE, CRY_MODE_WEAK
	waitmoncry
	applymovement LOCALID_FOLCLORE_IARA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FolcloreRota4_Text_IaraVista, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_IARA, FolcloreRota4_Movement_IaraFoge
	waitmovement 0
	playse SE_M_SURF
	removeobject LOCALID_FOLCLORE_IARA
	setflag FLAG_FOLCLORE_IARA_ROTA4
	setvar VAR_FOLCLORE_IARA, 1
	addvar VAR_FOLCLORE_PROGRESS, 1
	msgbox FolcloreRota4_Text_IaraSumiu, MSGBOX_DEFAULT
	releaseall
	end

FolcloreRota4_Movement_IaraFoge:
	walk_fast_up
	walk_fast_up
	step_end

FolcloreRota4_EventScript_IaraFala::
	msgbox FolcloreRota4_Text_IaraVista, MSGBOX_NPC
	end

FolcloreRota4_EventScript_Pescador::
	msgbox FolcloreRota4_Text_Pescador, MSGBOX_NPC
	end

FolcloreRota4_EventScript_Bloqueio::
	msgbox FolcloreRota4_Text_Bloqueio, MSGBOX_NPC
	end

FolcloreRota4_EventScript_Placa::
	msgbox FolcloreRota4_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota4_Text_IaraVista:
	.string "Uma criatura azul, com uma juba\n"
	.string "que parece água, está ferida...\p"
	.string "É a IARA, a mãe-d'água!$"

FolcloreRota4_Text_IaraSumiu:
	.string "A IARA mergulhou e sumiu no mar.\p"
	.string "Quem teria feito mal a ela?$"

FolcloreRota4_Text_Pescador:
	.string "A água do mangue está baixando a\n"
	.string "cada dia. Vi uns homens de roupa\l"
	.string "escura mexendo no rio, lá pro\l"
	.string "cerrado...$"

FolcloreRota4_Text_Bloqueio:
	.string "A estrada para o PEQUIZAL está\n"
	.string "interditada por enquanto.\p"
	.string "Volte daqui a pouco!$"

FolcloreRota4_Text_Placa:
	.string "ROTA 4 - MANGUE\n"
	.string "Sul: PEQUIZAL$"
