@ Pokémon: Folclore — Brasa Alta: cidade do vulcão, ginásio 6 (Fogo, Malasartes).

FolcloreBrasaAlta_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreBrasaAlta_OnTransition
	.byte 0

FolcloreBrasaAlta_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	end

FolcloreBrasaAlta_EventScript_Contador::
	msgbox FolcloreBrasaAlta_Text_Contador, MSGBOX_NPC
	end

FolcloreBrasaAlta_EventScript_Banhista::
	msgbox FolcloreBrasaAlta_Text_Banhista, MSGBOX_NPC
	end

FolcloreBrasaAlta_EventScript_Vendedor::
	msgbox FolcloreBrasaAlta_Text_Vendedor, MSGBOX_NPC
	end

FolcloreBrasaAlta_EventScript_Bombeiro::
	msgbox FolcloreBrasaAlta_Text_Bombeiro, MSGBOX_NPC
	end

FolcloreBrasaAlta_EventScript_Placa::
	msgbox FolcloreBrasaAlta_Text_Placa, MSGBOX_SIGN
	end

FolcloreBrasaAlta_EventScript_PlacaGinasio::
	msgbox FolcloreBrasaAlta_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreBrasaAlta_Text_Contador:
	.string "Senta aqui, que eu conto do\n"
	.string "BOITATÁ.\p"
	.string "É uma serpente de fogo com olhos\n"
	.string "enormes. Ela vigia a mata e\l"
	.string "castiga quem põe fogo nela.\p"
	.string "Faz tempo que ninguém vê... mas o\n"
	.string "MONTE BRASA anda soltando\l"
	.string "fumaça de novo.$"

FolcloreBrasaAlta_Text_Banhista:
	.string "A água da fonte termal vem\n"
	.string "quentinha lá do vulcão.\p"
	.string "Não tem nada melhor depois de uma\n"
	.string "viagem!$"

FolcloreBrasaAlta_Text_Vendedor:
	.string "Olha o pé de moleque! Fresquinho!\p"
	.string "...Ah, é só enfeite. Não está à\n"
	.string "venda.$"

FolcloreBrasaAlta_Text_Bombeiro:
	.string "O caminho do MONTE BRASA está\n"
	.string "fechado.\p"
	.string "O vulcão está soltando muita\n"
	.string "fumaça. Ninguém sobe até a gente\l"
	.string "ter certeza que é seguro.$"

FolcloreBrasaAlta_Text_Placa:
	.string "BRASA ALTA\n"
	.string "Aos pés do MONTE BRASA.$"

FolcloreBrasaAlta_Text_PlacaGinasio:
	.string "GINÁSIO POKÉMON DE BRASA ALTA\n"
	.string "Líder: MALASARTES, o espertalhão!$"
