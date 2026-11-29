@ Pokémon: Folclore — Rota 16: rio até o Santuário da Iara, bloqueado pelos barcos do Corpo-Seco.

FolcloreRota16_MapScripts::
	.byte 0

FolcloreRota16_EventScript_Placa::
	msgbox FolcloreRota16_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota16_Text_Placa:
	.string "ROTA 16 - RIO DA IARA\p"
	.string "Sul: CIDADE JACI$"

FolcloreRota16_EventScript_Recruta1::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_1, FolcloreRota16_Text_Recruta1Intro, FolcloreRota16_Text_Recruta1Derrota
	msgbox FolcloreRota16_Text_Recruta1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota16_Text_Recruta1Intro:
	.string "O rio é do CORPO-SECO agora!$"

FolcloreRota16_Text_Recruta1Derrota:
	.string "Afundei o barco!$"

FolcloreRota16_Text_Recruta1Depois:
	.string "O DOUTOR VAZ já está no\n"
	.string "santuário.$"

FolcloreRota16_EventScript_Recruta2::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_2, FolcloreRota16_Text_Recruta2Intro, FolcloreRota16_Text_Recruta2Derrota
	msgbox FolcloreRota16_Text_Recruta2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota16_Text_Recruta2Intro:
	.string "Ninguém chega perto da IARA!$"

FolcloreRota16_Text_Recruta2Derrota:
	.string "Chegou...$"

FolcloreRota16_Text_Recruta2Depois:
	.string "A máquina está carregada com a\n"
	.string "energia da usina.$"

FolcloreRota16_EventScript_Recruta3::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_3, FolcloreRota16_Text_Recruta3Intro, FolcloreRota16_Text_Recruta3Derrota
	msgbox FolcloreRota16_Text_Recruta3Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota16_Text_Recruta3Intro:
	.string "Último barco! Você não passa!$"

FolcloreRota16_Text_Recruta3Derrota:
	.string "Passou...$"

FolcloreRota16_Text_Recruta3Depois:
	.string "Vai, então. O chefe acaba com\n"
	.string "você.$"
