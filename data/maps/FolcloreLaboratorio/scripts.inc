@ Pokémon: Folclore — Laboratório Abandonado (pós-jogo): o projeto secreto do Doutor Vaz.

FolcloreLaboratorio_MapScripts::
	.byte 0

FolcloreLaboratorio_EventScript_Pesquisador::
	msgbox FolcloreLaboratorio_Text_Pesquisador, MSGBOX_NPC
	end

FolcloreLaboratorio_Text_Pesquisador:
	.string "A SCORZA me mandou estudar\n"
	.string "este lugar. Era o laboratório\l"
	.string "secreto do DOUTOR VAZ.\p"
	.string "Leia os diários. O que ele fez\n"
	.string "aqui é assustador.$"

FolcloreLaboratorio_EventScript_Diario1::
	msgbox FolcloreLaboratorio_Text_Diario1, MSGBOX_SIGN
	end

FolcloreLaboratorio_Text_Diario1:
	.string "DIÁRIO DO DR. VAZ, PÁGINA 1\p"
	.string "Consegui um fio de cabelo do\n"
	.string "MEW tirado do cofre da SCORZA.\l"
	.string "Eles nem perceberam.$"

FolcloreLaboratorio_EventScript_Diario2::
	msgbox FolcloreLaboratorio_Text_Diario2, MSGBOX_SIGN
	end

FolcloreLaboratorio_Text_Diario2:
	.string "DIÁRIO DO DR. VAZ, PÁGINA 2\p"
	.string "O clone cresce rápido demais.\n"
	.string "É forte, mas não tem alma.\l"
	.string "Como o CORPO-SECO da lenda.$"

FolcloreLaboratorio_EventScript_Diario3::
	msgbox FolcloreLaboratorio_Text_Diario3, MSGBOX_SIGN
	end

FolcloreLaboratorio_Text_Diario3:
	.string "DIÁRIO DO DR. VAZ, PÁGINA 3\p"
	.string "Ele quebrou o tanque. Nem o\n"
	.string "céu nem a terra o aceitam. Vou\l"
	.string "chamar meu grupo de\l"
	.string "CORPO-SECO.$"

FolcloreLaboratorio_EventScript_Diario4::
	msgbox FolcloreLaboratorio_Text_Diario4, MSGBOX_SIGN
	end

FolcloreLaboratorio_Text_Diario4:
	.string "DIÁRIO DO DR. VAZ, PÁGINA 4\p"
	.string "Se o MEW original o encontrar,\n"
	.string "talvez ele se acalme.\l"
	.string "Talvez...$"
