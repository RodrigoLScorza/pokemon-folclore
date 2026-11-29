@ Pokémon: Folclore — Cidade Ipê: sede da Scorza Corporation e ginásio 1 (Iracema).

FolcloreCidadeIpe_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreCidadeIpe_OnTransition
	.byte 0

FolcloreCidadeIpe_OnTransition:
	setflag FLAG_VISITED_RUSTBORO_CITY
	end

@ Guia da Trilha dos Pés Virados, na saída leste (a Rota 2 ainda vai ficar aqui).
FolcloreCidadeIpe_EventScript_Guia::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_POKEMON_GET, FolcloreCidadeIpe_EventScript_GuiaSemPokemon
	msgbox FolcloreCidadeIpe_Text_GuiaPergunta, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreCidadeIpe_EventScript_GuiaNao
	msgbox FolcloreCidadeIpe_Text_GuiaVai, MSGBOX_DEFAULT
	closemessage
	special StartFolcloreTestDungeon
	waitstate
	msgbox FolcloreCidadeIpe_Text_GuiaVolta, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeIpe_EventScript_GuiaSemPokemon::
	msgbox FolcloreCidadeIpe_Text_GuiaSemPokemon, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeIpe_EventScript_GuiaNao::
	msgbox FolcloreCidadeIpe_Text_GuiaNao, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeIpe_EventScript_Funcionario::
	msgbox FolcloreCidadeIpe_Text_Funcionario, MSGBOX_NPC
	end

FolcloreCidadeIpe_EventScript_Moradora::
	msgbox FolcloreCidadeIpe_Text_Moradora, MSGBOX_NPC
	end

FolcloreCidadeIpe_EventScript_Contadora::
	msgbox FolcloreCidadeIpe_Text_Contadora, MSGBOX_NPC
	end

FolcloreCidadeIpe_EventScript_Fa::
	msgbox FolcloreCidadeIpe_Text_Fa, MSGBOX_NPC
	end

FolcloreCidadeIpe_EventScript_Placa::
	msgbox FolcloreCidadeIpe_Text_Placa, MSGBOX_SIGN
	end

FolcloreCidadeIpe_EventScript_PlacaGinasio::
	msgbox FolcloreCidadeIpe_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreCidadeIpe_EventScript_PortaFechada::
	msgbox FolcloreCidadeIpe_Text_PortaFechada, MSGBOX_SIGN
	end

FolcloreCidadeIpe_Text_GuiaSemPokemon:
	.string "Sou o guia da TRILHA DOS PÉS\n"
	.string "VIRADOS. Ela começa aqui, a leste.\p"
	.string "Sem um Pokémon, não levo ninguém.\n"
	.string "Passe na SCORZA primeiro.$"

FolcloreCidadeIpe_Text_GuiaPergunta:
	.string "Sou o guia da TRILHA DOS PÉS\n"
	.string "VIRADOS.\p"
	.string "São três andares de mata fechada.\n"
	.string "Quer entrar?$"

FolcloreCidadeIpe_Text_GuiaVai:
	.string "Boa sorte! E se vir pegadas\n"
	.string "andando ao contrário, não siga.$"

FolcloreCidadeIpe_Text_GuiaNao:
	.string "Quando quiser, é só falar comigo.$"

FolcloreCidadeIpe_Text_GuiaVolta:
	.string "Voltou sem um arranhão! A mata\n"
	.string "ensina quem presta atenção.$"

FolcloreCidadeIpe_Text_Funcionario:
	.string "Boas-vindas à SCORZA CORPORATION!\p"
	.string "Os estagiários se apresentam à\n"
	.string "DRA. JACIRA, lá dentro.$"

FolcloreCidadeIpe_Text_Moradora:
	.string "A IRACEMA, líder do ginásio, voa\n"
	.string "com os Pokémon dela todo fim de\l"
	.string "tarde. É lindo de ver!$"

FolcloreCidadeIpe_Text_Contadora:
	.string "Já ouviu o canto do UIRAPURU?\p"
	.string "Dizem que quem ouve tem sorte pro\n"
	.string "resto da vida.\p"
	.string "Ninguém sabe onde ele canta...\n"
	.string "Dizem que só canta pra quem\l"
	.string "venceu a LIGA.$"

FolcloreCidadeIpe_Text_Fa:
	.string "O ginásio da IRACEMA é de Pokémon\n"
	.string "voadores.\p"
	.string "Pokémon de PEDRA ou ELÉTRICO se\n"
	.string "dão bem contra eles!$"

FolcloreCidadeIpe_Text_Placa:
	.string "CIDADE IPÊ\n"
	.string "Sede da SCORZA CORPORATION$"

FolcloreCidadeIpe_Text_PlacaGinasio:
	.string "GINÁSIO POKéMON DA CIDADE IPÊ\n"
	.string "Líder: IRACEMA, a brisa do céu!$"

FolcloreCidadeIpe_Text_PortaFechada:
	.string "A porta está trancada.$"

@ Não deixa seguir para a Rota 2 sem vencer o ginásio da Iracema.
FolcloreCidadeIpe_EventScript_SemInsignia::
	goto_if_set FLAG_BADGE02_GET, FolcloreCidadeIpe_EventScript_SemInsigniaFim
	lockall
	msgbox FolcloreCidadeIpe_Text_SemInsignia, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	releaseall
FolcloreCidadeIpe_EventScript_SemInsigniaFim::
	end

FolcloreCidadeIpe_Text_SemInsignia:
	.string "Uma voz ecoa no rádio da SCORZA:\p"
	.string "{PLAYER}, antes de sair da cidade,\n"
	.string "vença a IRACEMA no ginásio!\p"
	.string "Sem a primeira insígnia, a SCORZA\n"
	.string "não libera o estágio de campo.$"
