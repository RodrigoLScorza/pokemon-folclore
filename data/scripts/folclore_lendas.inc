@ Pokémon: Folclore — altares das Lendas de Pindorama (pós-jogo).
@ VAR_0x8004 = grupo do lugar (ver include/folclore_lendas.h).

Folclore_EventScript_Altar::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Folclore_EventScript_AltarAntes
Folclore_EventScript_AltarLiberado::
	special Folclore_ProximaLenda
	goto_if_eq VAR_RESULT, 1, Folclore_EventScript_AltarVazio
	goto_if_eq VAR_RESULT, 2, Folclore_EventScript_AltarHora
	goto_if_eq VAR_RESULT, 3, Folclore_EventScript_AltarPaginas
	bufferspeciesname STR_VAR_1, VAR_0x8005
	msgbox Folclore_Text_AltarAparece, MSGBOX_DEFAULT
	closemessage
	special Folclore_PrepararLenda
	playmoncry VAR_0x8005, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	release
	end

Folclore_EventScript_AltarAntes::
	msgbox Folclore_Text_AltarAntes, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_AltarVazio::
	msgbox Folclore_Text_AltarVazio, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_AltarHora::
	msgbox Folclore_Text_AltarHora, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_AltarPaginas::
	msgbox Folclore_Text_AltarPaginas, MSGBOX_DEFAULT
	release
	end

Folclore_EventScript_Altar0::
	setvar VAR_0x8004, 0
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar1::
	setvar VAR_0x8004, 1
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar2::
	setvar VAR_0x8004, 2
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar3::
	setvar VAR_0x8004, 3
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar4::
	setvar VAR_0x8004, 4
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar5::
	setvar VAR_0x8004, 5
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar6::
	setvar VAR_0x8004, 6
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar7::
	setvar VAR_0x8004, 7
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar8::
	setvar VAR_0x8004, 8
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar9::
	setvar VAR_0x8004, 9
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar10::
	setvar VAR_0x8004, 10
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar11::
	setvar VAR_0x8004, 11
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar12::
	setvar VAR_0x8004, 12
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar13::
	setvar VAR_0x8004, 13
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar14::
	setvar VAR_0x8004, 14
	goto Folclore_EventScript_Altar

Folclore_EventScript_Altar15::
	setvar VAR_0x8004, 15
	goto Folclore_EventScript_Altar

Folclore_Text_AltarAntes:
	.string "Uma pedra antiga, cheia de\n"
	.string "desenhos. Dá pra sentir uma\l"
	.string "presença forte aqui...\p"
	.string "Talvez ela só apareça para um\n"
	.string "campeão.$"

Folclore_Text_AltarAparece:
	.string "A pedra brilha e o ar fica\n"
	.string "pesado...\p"
	.string "{STR_VAR_1} apareceu!$"

Folclore_Text_AltarVazio:
	.string "A pedra está quieta. As lendas\n"
	.string "deste lugar já estão com você.$"

Folclore_Text_AltarHora:
	.string "A pedra está fria. Dizem que\n"
	.string "aqui as lendas só aparecem nas\l"
	.string "noites de sexta-feira.$"

Folclore_Text_AltarPaginas:
	.string "Ainda falta registrar mais\n"
	.string "Pokémon. A cada 25 espécies\l"
	.string "capturadas, uma nova lenda\l"
	.string "aparece.$"
