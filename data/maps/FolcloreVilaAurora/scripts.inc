@ Pokémon: Folclore — Vila Aurora, cidade inicial (sem ginásio).

FolcloreVilaAurora_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreVilaAurora_OnTransition
	.byte 0

FolcloreVilaAurora_OnTransition:
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	end

FolcloreVilaAurora_EventScript_Contador::
	msgbox FolcloreVilaAurora_Text_Contador, MSGBOX_NPC
	end

FolcloreVilaAurora_EventScript_Menino::
	msgbox FolcloreVilaAurora_Text_Menino, MSGBOX_NPC
	end

FolcloreVilaAurora_EventScript_Mulher::
	msgbox FolcloreVilaAurora_Text_Mulher, MSGBOX_NPC
	end

FolcloreVilaAurora_EventScript_Vizinho::
	msgbox FolcloreVilaAurora_Text_Vizinho, MSGBOX_NPC
	end

FolcloreVilaAurora_EventScript_Placa::
	msgbox FolcloreVilaAurora_Text_Placa, MSGBOX_SIGN
	end

FolcloreVilaAurora_EventScript_CaixaCasa::
	msgbox FolcloreVilaAurora_Text_CaixaCasa, MSGBOX_SIGN
	end

FolcloreVilaAurora_EventScript_CaixaCida::
	msgbox FolcloreVilaAurora_Text_CaixaCida, MSGBOX_SIGN
	end

FolcloreVilaAurora_EventScript_PortaFechada::
	msgbox FolcloreVilaAurora_Text_PortaFechada, MSGBOX_SIGN
	end

FolcloreVilaAurora_Text_Contador:
	.string "Senta aí, jovem. Conhece o causo\n"
	.string "do CURUPIRA?\p"
	.string "Ele protege a mata e tem os pés\n"
	.string "virados pra trás.\p"
	.string "Quem segue as pegadas dele acaba\n"
	.string "indo pro lado contrário!\p"
	.string "Lá pros lados da CIDADE IPÊ tem uma\n"
	.string "trilha cheinha dessas pegadas...$"

FolcloreVilaAurora_Text_Menino:
	.string "Meu sonho é ter um Pokémon!\n"
	.string "Mas minha mãe diz que tenho que\l"
	.string "esperar mais um pouco.$"

FolcloreVilaAurora_Text_Mulher:
	.string "Bom dia! Hoje é o grande dia do\n"
	.string "estágio, né? A vila toda já sabe!$"

FolcloreVilaAurora_Text_Vizinho:
	.string "A ROTA 1 fica logo ali, ao norte.\p"
	.string "Sem Pokémon, o mato alto não é\n"
	.string "lugar pra ficar parado!$"

FolcloreVilaAurora_Text_Placa:
	.string "VILA AURORA\n"
	.string "Onde o dia começa.$"

FolcloreVilaAurora_Text_CaixaCasa:
	.string "Casa de {PLAYER}$"

FolcloreVilaAurora_Text_CaixaCida:
	.string "Casa da DONA CIDA$"

FolcloreVilaAurora_Text_PortaFechada:
	.string "A porta está trancada.$"
