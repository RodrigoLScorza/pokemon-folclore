@ Pokémon: Folclore — Ilha do Saci (pós-jogo): o redemoinho, Tornadus, Landorus e Enamorus.

FolcloreIlhaSaci_MapScripts::
	.byte 0

FolcloreIlhaSaci_EventScript_Barqueiro::
	lock
	faceplayer
	msgbox FolcloreIlhaSaci_Text_Barqueiro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreIlhaSaci_EventScript_BarqueiroNao
	closemessage
	warp MAP_FOLCLORE_PLANALTO, 7, 19
	waitstate
	release
	end

FolcloreIlhaSaci_EventScript_BarqueiroNao::
	release
	end

FolcloreIlhaSaci_Text_Barqueiro:
	.string "Quer voltar pro PLANALTO DAS\n"
	.string "LENDAS?$"

FolcloreIlhaSaci_EventScript_Menino::
	msgbox FolcloreIlhaSaci_Text_Menino, MSGBOX_NPC
	end

FolcloreIlhaSaci_Text_Menino:
	.string "Você viu um redemoinho passar?\n"
	.string "Era o SACI! Ele roubou meu\l"
	.string "chapéu e saiu rindo!\p"
	.string "Dizem que três forças do vento\n"
	.string "moram nesta ilha.$"
