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
@ --- pós-jogo ---
FolclorePlanalto_Text_BarqueiroFechado:
	.string "O mar até lá é bravo demais.\n"
	.string "Só levo campeões da LIGA!$"

FolclorePlanalto_EventScript_Barqueiro::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FolclorePlanalto_EventScript_BarqueiroFechado
	msgbox FolclorePlanalto_Text_Barqueiro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolclorePlanalto_EventScript_BarqueiroNao
	closemessage
	warp MAP_FOLCLORE_ILHA_SACI, 14, 21
	waitstate
	release
	end

FolclorePlanalto_EventScript_BarqueiroNao::
	release
	end

FolclorePlanalto_EventScript_BarqueiroFechado::
	msgbox FolclorePlanalto_Text_BarqueiroFechado, MSGBOX_DEFAULT
	release
	end

FolclorePlanalto_Text_Barqueiro:
	.string "Quer ir pra ILHA DO SACI? Lá\n"
	.string "venta tanto que até o\l"
	.string "redemoinho tem dono!$"

FolclorePlanalto_EventScript_Torre::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FolclorePlanalto_EventScript_TorreFechada
	msgbox FolclorePlanalto_Text_Torre, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolclorePlanalto_EventScript_TorreNao
	closemessage
	special StartFolcloreTowerDungeon
	waitstate
	goto_if_eq VAR_RESULT, FALSE, FolclorePlanalto_EventScript_TorreNao
	msgbox FolclorePlanalto_Text_TorreTopo, MSGBOX_DEFAULT
	setvar VAR_0x8004, 14
	goto Folclore_EventScript_AltarLiberado

FolclorePlanalto_EventScript_TorreFechada::
	msgbox FolclorePlanalto_Text_TorreFechada, MSGBOX_DEFAULT
FolclorePlanalto_EventScript_TorreNao::
	release
	end

FolclorePlanalto_Text_Torre:
	.string "Sou o guardião da TORRE DO\n"
	.string "TEMPO. São 20 andares que\l"
	.string "mudam a cada visita.\p"
	.string "No topo, as eras do passado\n"
	.string "mostram uma lenda. Quer subir?$"

FolclorePlanalto_Text_TorreTopo:
	.string "Você chegou ao topo da TORRE\n"
	.string "DO TEMPO! Uma era do passado\l"
	.string "se abre diante de você...$"

FolclorePlanalto_Text_TorreFechada:
	.string "A TORRE DO TEMPO só abre para\n"
	.string "o campeão da LIGA.$"
