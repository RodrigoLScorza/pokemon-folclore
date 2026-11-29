@ Pokémon: Folclore — Rota 1 (campo), entre a Vila Aurora e a Cidade Ipê.

FolcloreRota1_MapScripts::
	.byte 0

FolcloreRota1_EventScript_Garoto::
	msgbox FolcloreRota1_Text_Garoto, MSGBOX_NPC
	end

FolcloreRota1_EventScript_Moca::
	msgbox FolcloreRota1_Text_Moca, MSGBOX_NPC
	end

FolcloreRota1_EventScript_Cacador::
	msgbox FolcloreRota1_Text_Cacador, MSGBOX_NPC
	end

FolcloreRota1_EventScript_Placa::
	msgbox FolcloreRota1_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota1_Text_Garoto:
	.string "Eu vi um Pokémon se mexendo no\n"
	.string "mato alto! Sem Pokémon, é melhor\l"
	.string "nem chegar perto.$"

FolcloreRota1_Text_Moca:
	.string "A SCORZA CORPORATION? Fica na\n"
	.string "CIDADE IPÊ, aqui ao norte.\p"
	.string "É aquele prédio enorme, não tem\n"
	.string "como errar!$"

FolcloreRota1_Text_Cacador:
	.string "Quando tiver um Pokémon, volte\n"
	.string "aqui. Esse mato muda de bicho\l"
	.string "toda hora, de dia e de noite!$"

FolcloreRota1_Text_Placa:
	.string "ROTA 1\n"
	.string "Norte: CIDADE IPÊ  Sul: VILA AURORA$"
