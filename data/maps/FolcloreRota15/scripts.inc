@ Pokémon: Folclore — Rota 15: descida da montanha até a Cidade Jaci.

FolcloreRota15_MapScripts::
	.byte 0

FolcloreRota15_EventScript_Placa::
	msgbox FolcloreRota15_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota15_Text_Placa:
	.string "ROTA 15 - DESCIDA DO RIO\p"
	.string "Norte: CIDADE JACI$"

FolcloreRota15_EventScript_Ranger::
	trainerbattle_single TRAINER_CHIP, FolcloreRota15_Text_RangerIntro, FolcloreRota15_Text_RangerDerrota
	msgbox FolcloreRota15_Text_RangerDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota15_Text_RangerIntro:
	.string "Protejo esta mata! Mostre seu\n"
	.string "valor!$"

FolcloreRota15_Text_RangerDerrota:
	.string "A mata está bem servida.$"

FolcloreRota15_Text_RangerDepois:
	.string "JACI é a cidade da lua. De\n"
	.string "noite ela brilha.$"

FolcloreRota15_EventScript_Pescador::
	trainerbattle_single TRAINER_FOSTER, FolcloreRota15_Text_PescadorIntro, FolcloreRota15_Text_PescadorDerrota
	msgbox FolcloreRota15_Text_PescadorDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota15_Text_PescadorIntro:
	.string "O rio desce a montanha e eu\n"
	.string "desço junto!$"

FolcloreRota15_Text_PescadorDerrota:
	.string "Afundei!$"

FolcloreRota15_Text_PescadorDepois:
	.string "O líder de JACI cria dragões.\n"
	.string "Leve gelo!$"
