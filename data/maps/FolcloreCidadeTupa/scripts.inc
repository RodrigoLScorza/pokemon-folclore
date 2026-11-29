@ Pokémon: Folclore — Cidade Tupã (serra), cidade do ginásio 4 (Elétrico, líder Aruã).

FolcloreCidadeTupa_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreCidadeTupa_OnTransition
	.byte 0

FolcloreCidadeTupa_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	end

FolcloreCidadeTupa_EventScript_Contadora::
	msgbox FolcloreCidadeTupa_Text_Contadora, MSGBOX_NPC
	end

FolcloreCidadeTupa_EventScript_Cientista::
	msgbox FolcloreCidadeTupa_Text_Cientista, MSGBOX_NPC
	end

FolcloreCidadeTupa_EventScript_Menino::
	msgbox FolcloreCidadeTupa_Text_Menino, MSGBOX_NPC
	end

FolcloreCidadeTupa_EventScript_Operario::
	msgbox FolcloreCidadeTupa_Text_Operario, MSGBOX_NPC
	end

FolcloreCidadeTupa_EventScript_Placa::
	msgbox FolcloreCidadeTupa_Text_Placa, MSGBOX_SIGN
	end

FolcloreCidadeTupa_EventScript_PlacaGinasio::
	msgbox FolcloreCidadeTupa_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolcloreCidadeTupa_EventScript_PortaFechada::
	msgbox FolcloreCidadeTupa_Text_PortaFechada, MSGBOX_SIGN
	end

FolcloreCidadeTupa_Text_Contadora:
	.string "Senta aqui, que eu te conto.\p"
	.string "Antes de tudo existir, TUPÃ fez o\n"
	.string "céu, a terra e as águas.\p"
	.string "Quando ele atravessa o céu, o\n"
	.string "trovão ronca e o relâmpago corta\l"
	.string "a noite.\p"
	.string "Dizem que, depois que um jovem\n"
	.string "vencer a LIGA, um pássaro de\l"
	.string "raios vai pousar nesta serra...$"

FolcloreCidadeTupa_Text_Cientista:
	.string "A usina lá de cima gera a energia\n"
	.string "de toda a região.\p"
	.string "Ultimamente tem gente estranha\n"
	.string "rondando por lá...$"

FolcloreCidadeTupa_Text_Menino:
	.string "Quando chove, os Pokémon elétricos\n"
	.string "ficam todos animados!$"

FolcloreCidadeTupa_Text_Operario:
	.string "A estrada pra serra de cima está\n"
	.string "fechada. Deslizamento por causa\l"
	.string "da chuva.\p"
	.string "Só liberamos pra quem tiver a\n"
	.string "insígnia do ARUÃ. Lá em cima o\l"
	.string "caminho é perigoso!$"

FolcloreCidadeTupa_Text_Placa:
	.string "CIDADE TUPÃ\n"
	.string "Onde o céu conversa com a serra.$"

FolcloreCidadeTupa_Text_PlacaGinasio:
	.string "GINÁSIO POKÉMON DE TUPÃ\n"
	.string "Líder: ARUÃ, o raio da serra!$"

FolcloreCidadeTupa_Text_PortaFechada:
	.string "A porta está trancada.$"
