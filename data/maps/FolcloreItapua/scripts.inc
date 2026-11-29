@ Pokémon: Folclore — Itapuã: cidade das pedras na praia; ginásio 7 (Pedra, Bento).

FolcloreItapua_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreItapua_OnTransition
	.byte 0

FolcloreItapua_OnTransition:
	setflag FLAG_VISITED_MOSSDEEP_CITY
	end

FolcloreItapua_EventScript_Placa::
	msgbox FolcloreItapua_Text_Placa, MSGBOX_SIGN
	end

FolcloreItapua_Text_Placa:
	.string "ITAPUÃ\p"
	.string "Onde as pedras contam\n"
	.string "histórias.$"

FolcloreItapua_EventScript_PlacaGinasio::
	msgbox FolcloreItapua_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreItapua_Text_PlacaGinasio:
	.string "GINÁSIO POKÉMON DE ITAPUÃ\p"
	.string "Líder: BENTO, firme como\n"
	.string "pedra!$"

FolcloreItapua_EventScript_PortaFechada::
	msgbox FolcloreItapua_Text_PortaFechada, MSGBOX_SIGN
	end

FolcloreItapua_Text_PortaFechada:
	.string "A porta está trancada.$"

FolcloreItapua_EventScript_Contador::
	msgbox FolcloreItapua_Text_Contador, MSGBOX_NPC
	end

FolcloreItapua_Text_Contador:
	.string "Senta que eu conto do\n"
	.string "MAPINGUARI.\p"
	.string "Um bicho enorme, peludo, com a\n"
	.string "boca na barriga. Vive na\l"
	.string "caverna da montanha, a caminho\l"
	.string "da CIDADE JACI.\p"
	.string "Ele não deixa ninguém passar.\n"
	.string "Só quem é forte de verdade.$"

FolcloreItapua_EventScript_Guarda::
	msgbox FolcloreItapua_Text_Guarda, MSGBOX_NPC
	end

FolcloreItapua_Text_Guarda:
	.string "O caminho pra montanha é\n"
	.string "perigoso. Só passa quem tiver\l"
	.string "a insígnia do BENTO!$"

FolcloreItapua_EventScript_Moca::
	msgbox FolcloreItapua_Text_Moca, MSGBOX_NPC
	end

FolcloreItapua_Text_Moca:
	.string "As ruínas de ITAPUÃ têm\n"
	.string "desenhos antigos de gigantes\l"
	.string "de pedra. Ninguém sabe o que\l"
	.string "significam.$"
