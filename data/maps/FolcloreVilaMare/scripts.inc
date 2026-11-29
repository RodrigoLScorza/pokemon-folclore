@ Pokémon: Folclore — Vila Maré (litoral), cidade do ginásio 2 (Água, líder Janaína).

FolcloreVilaMare_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreVilaMare_OnTransition
	.byte 0

FolcloreVilaMare_OnTransition:
	setflag FLAG_VISITED_DEWFORD_TOWN
	end

FolcloreVilaMare_EventScript_Contadora::
	msgbox FolcloreVilaMare_Text_Contadora, MSGBOX_NPC
	end

FolcloreVilaMare_EventScript_Pescador::
	msgbox FolcloreVilaMare_Text_Pescador, MSGBOX_NPC
	end

FolcloreVilaMare_EventScript_Mulher::
	msgbox FolcloreVilaMare_Text_Mulher, MSGBOX_NPC
	end

FolcloreVilaMare_EventScript_Mangue::
	msgbox FolcloreVilaMare_Text_Mangue, MSGBOX_NPC
	end

FolcloreVilaMare_EventScript_Placa::
	msgbox FolcloreVilaMare_Text_Placa, MSGBOX_SIGN
	end

FolcloreVilaMare_EventScript_PlacaGinasio::
	msgbox FolcloreVilaMare_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreVilaMare_EventScript_GinasioFechado::
	msgbox FolcloreVilaMare_Text_GinasioFechado, MSGBOX_SIGN
	end

FolcloreVilaMare_EventScript_PortaFechada::
	msgbox FolcloreVilaMare_Text_PortaFechada, MSGBOX_SIGN
	end

FolcloreVilaMare_Text_Contadora:
	.string "Conhece a IARA, a mãe-d'água?\p"
	.string "Dizem que ela canta no mar pra\n"
	.string "proteger os peixes e o mangue.\p"
	.string "Ultimamente o canto dela anda\n"
	.string "triste... Coisa boa não é.$"

FolcloreVilaMare_Text_Pescador:
	.string "O mar está calmo hoje. Bom pra\n"
	.string "pescar e pra treinar Pokémon de\l"
	.string "água!$"

FolcloreVilaMare_Text_Mulher:
	.string "Veio da TRILHA? Corajoso! Descanse\n"
	.string "no Centro Pokémon da vila.$"

FolcloreVilaMare_Text_Mangue:
	.string "O mangue lá pro sul está secando,\n"
	.string "e ninguém sabe por quê.\p"
	.string "Só deixo passar quem tiver a\n"
	.string "INSÍGNIA da JANAÍNA.$"

FolcloreVilaMare_Text_Placa:
	.string "VILA MARÉ\n"
	.string "Onde o mar canta.$"

FolcloreVilaMare_Text_PlacaGinasio:
	.string "GINÁSIO POKéMON DA VILA MARÉ\n"
	.string "Líder: JANAÍNA, a onda que não para!$"

FolcloreVilaMare_Text_GinasioFechado:
	.string "Um aviso na porta:\n"
	.string "“Saí para o mar. Volto logo!\l"
	.string "- JANAÍNA”$"

FolcloreVilaMare_Text_PortaFechada:
	.string "A porta está trancada.$"
