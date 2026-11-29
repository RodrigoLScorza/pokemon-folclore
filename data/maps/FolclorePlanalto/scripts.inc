@ Pokémon: Folclore — Planalto das Lendas: a sede da Liga.

FolclorePlanalto_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolclorePlanalto_OnTransition
	.byte 0

FolclorePlanalto_OnTransition:
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	end

FolclorePlanalto_EventScript_Placa::
	msgbox FolclorePlanalto_Text_Placa, MSGBOX_SIGN
	end

FolclorePlanalto_Text_Placa:
	.string "PLANALTO DAS LENDAS\p"
	.string "Sede da LIGA POKÉMON de\n"
	.string "Pindorama.$"

FolclorePlanalto_EventScript_Guarda::
	msgbox FolclorePlanalto_Text_Guarda, MSGBOX_NPC
	end

FolclorePlanalto_Text_Guarda:
	.string "Só entra na LIGA quem tem as\n"
	.string "oito insígnias de Pindorama.\p"
	.string "...Você tem! Pode passar. Boa\n"
	.string "sorte!$"
