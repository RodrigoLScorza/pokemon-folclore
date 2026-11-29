@ Pokémon: Folclore — Vila Candeia: vila das velas, ginásio 5 (Fantasma, Dona Lurdes).

FolcloreVilaCandeia_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreVilaCandeia_OnTransition
	.byte 0

FolcloreVilaCandeia_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	end

FolcloreVilaCandeia_EventScript_Contadora::
	msgbox FolcloreVilaCandeia_Text_Contadora, MSGBOX_NPC
	end

FolcloreVilaCandeia_EventScript_Rezadeira::
	msgbox FolcloreVilaCandeia_Text_Rezadeira, MSGBOX_NPC
	end

FolcloreVilaCandeia_EventScript_Menino::
	msgbox FolcloreVilaCandeia_Text_Menino, MSGBOX_NPC
	end

FolcloreVilaCandeia_EventScript_Guarda::
	msgbox FolcloreVilaCandeia_Text_Guarda, MSGBOX_NPC
	end

FolcloreVilaCandeia_EventScript_Placa::
	msgbox FolcloreVilaCandeia_Text_Placa, MSGBOX_SIGN
	end

FolcloreVilaCandeia_EventScript_PlacaGinasio::
	msgbox FolcloreVilaCandeia_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreVilaCandeia_Text_Contadora:
	.string "Senta, que a noite é longa.\p"
	.string "Quando a lua cheia sobe, a MULA\n"
	.string "SEM CABEÇA corre pelo campo,\l"
	.string "soltando fogo pelo pescoço.\p"
	.string "E o sétimo filho vira LOBISOMEM\n"
	.string "na sexta-feira...\p"
	.string "Depois que um jovem vencer a\n"
	.string "LIGA, dizem que as sombras da\l"
	.string "noite vão aparecer por aqui.$"

FolcloreVilaCandeia_Text_Rezadeira:
	.string "Cada vela acesa na janela é uma\n"
	.string "reza contra o que anda no escuro.$"

FolcloreVilaCandeia_Text_Menino:
	.string "Os Pokémon fantasma da DONA\n"
	.string "LURDES me dão medo... e eu adoro!$"

FolcloreVilaCandeia_Text_Guarda:
	.string "O caminho pra ponte velha só abre\n"
	.string "pra quem tem a insígnia da DONA\l"
	.string "LURDES.\p"
	.string "De noite aparece cada coisa por\n"
	.string "lá... Precisa ter coragem!$"

FolcloreVilaCandeia_Text_Placa:
	.string "VILA CANDEIA\n"
	.string "Uma vela acesa em cada janela.$"

FolcloreVilaCandeia_Text_PlacaGinasio:
	.string "GINÁSIO POKÉMON DE CANDEIA\n"
	.string "Líder: DONA LURDES, a benzedeira!$"
