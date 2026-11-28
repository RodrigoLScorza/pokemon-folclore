@ Pokémon: Folclore — Laboratório da Profa. Jacira, em Vila Maré.
@ (Usa o mapa DewfordTown_House1 do Emerald.)

DewfordTown_House1_MapScripts::
	.byte 0

DewfordTown_House1_EventScript_Jacira::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEMON_GET, DewfordTown_House1_EventScript_JaciraAfterStarter
	msgbox DewfordTown_House1_Text_JaciraWelcome, MSGBOX_DEFAULT
	closemessage
	special ChooseStarterFolclore
	waitstate
	setflag FLAG_SYS_POKEMON_GET
	msgbox DewfordTown_House1_Text_JaciraGreatChoice, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	msgbox DewfordTown_House1_Text_JaciraTrilha, MSGBOX_DEFAULT
	release
	end

DewfordTown_House1_EventScript_JaciraAfterStarter::
	msgbox DewfordTown_House1_Text_JaciraLater, MSGBOX_DEFAULT
	release
	end

DewfordTown_House1_Text_JaciraWelcome:
	.string "Ah, você chegou! Eu sou a Profa. Jacira.\p"
	.string "Que bom ter você no estágio aqui em\n"
	.string "Vila Maré!\p"
	.string "Antes de começar a pesquisa, você\n"
	.string "vai precisar de um parceiro.\p"
	.string "Escolha um destes três Pokémon.$"

DewfordTown_House1_Text_JaciraGreatChoice:
	.string "Ótima escolha! Cuide bem dele, e ele\n"
	.string "vai cuidar de você.\p"
	.string "Pegue estas Poké Balls. Toda pesquisa\n"
	.string "começa com um bom registro!$"

DewfordTown_House1_Text_JaciraTrilha:
	.string "Seu primeiro trabalho é catalogar os\n"
	.string "Pokémon da Trilha dos Pés Virados.\p"
	.string "O guia da trilha espera você no norte\n"
	.string "da vila.\p"
	.string "Dizem que lá os rastros andam ao\n"
	.string "contrário... Mas isso é só lenda.\l"
	.string "Eu acho.$"

DewfordTown_House1_Text_JaciraLater:
	.string "A líder do ginásio, Iracema, treina\n"
	.string "Pokémon voadores.\p"
	.string "Se quiser enfrentá-la, treine antes\n"
	.string "na Trilha dos Pés Virados.$"
