@ Pokémon: Folclore — Rota 5 (estrada do cerrado), do mangue até o Pequizal.

FolcloreRota5_MapScripts::
	.byte 0

FolcloreRota5_EventScript_Treinador1::
	trainerbattle_single TRAINER_CALVIN_1, FolcloreRota5_Text_T1Intro, FolcloreRota5_Text_T1Derrota
	msgbox FolcloreRota5_Text_T1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota5_EventScript_Treinador2::
	trainerbattle_single TRAINER_ALLEN, FolcloreRota5_Text_T2Intro, FolcloreRota5_Text_T2Derrota
	msgbox FolcloreRota5_Text_T2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota5_EventScript_Viajante::
	msgbox FolcloreRota5_Text_Viajante, MSGBOX_NPC
	end

FolcloreRota5_EventScript_Placa::
	msgbox FolcloreRota5_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota5_Text_T1Intro:
	.string "Peguei meus insetos no cerrado!\n"
	.string "Quer ver?$"

FolcloreRota5_Text_T1Derrota:
	.string "Eles ainda são casulinhos...$"

FolcloreRota5_Text_T1Depois:
	.string "O TIÃO, do Pequizal, sabe tudo de\n"
	.string "Pokémon inseto.$"

FolcloreRota5_Text_T2Intro:
	.string "Uma batalha na estrada? Topo!$"

FolcloreRota5_Text_T2Derrota:
	.string "Ai, perdi a pose!$"

FolcloreRota5_Text_T2Depois:
	.string "Daqui pra frente o mato vai\n"
	.string "ficando seco. É o cerrado!$"

FolcloreRota5_Text_Viajante:
	.string "Venho do cerrado. Por lá falam de\n"
	.string "uma tal de CAIPORA, que protege os\l"
	.string "bichos da mata.\p"
	.string "Dizem que ela anda montada num\n"
	.string "porco-do-mato!$"

FolcloreRota5_Text_Placa:
	.string "ROTA 5\n"
	.string "Sul: PEQUIZAL  Norte: MANGUE$"
