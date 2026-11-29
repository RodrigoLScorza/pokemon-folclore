@ Pokémon: Folclore — Rota 7: subida da serra, da Gruta do Sumidouro até a Cidade Tupã.

FolcloreRota7_MapScripts::
	.byte 0

FolcloreRota7_EventScript_Escalador::
	trainerbattle_single TRAINER_CLARK, FolcloreRota7_Text_EscIntro, FolcloreRota7_Text_EscDerrota
	msgbox FolcloreRota7_Text_EscDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota7_EventScript_Campista::
	trainerbattle_single TRAINER_ALAN, FolcloreRota7_Text_CampIntro, FolcloreRota7_Text_CampDerrota
	msgbox FolcloreRota7_Text_CampDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota7_EventScript_Montanhista::
	trainerbattle_single TRAINER_MIKE_2, FolcloreRota7_Text_MontIntro, FolcloreRota7_Text_MontDerrota
	msgbox FolcloreRota7_Text_MontDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota7_EventScript_Velho::
	msgbox FolcloreRota7_Text_Velho, MSGBOX_NPC
	end

FolcloreRota7_EventScript_Placa::
	msgbox FolcloreRota7_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota7_Text_Placa:
	.string "ROTA 7 - SUBIDA DA SERRA\n"
	.string "Norte: CIDADE TUPÃ$"

FolcloreRota7_Text_Velho:
	.string "Lá em cima, na CIDADE TUPÃ, quando\n"
	.string "o céu ronca, o povo diz que é\l"
	.string "TUPÃ passando.\p"
	.string "Quem escuta o trovão de perto\n"
	.string "nunca mais esquece.$"

FolcloreRota7_Text_EscIntro:
	.string "Subir a serra é bom, mas descer\n"
	.string "rolando é mais rápido!$"

FolcloreRota7_Text_EscDerrota:
	.string "Rolei mesmo...$"

FolcloreRota7_Text_EscDepois:
	.string "Os pulinhos da trilha só deixam\n"
	.string "descer. Pra subir, vá pelo\l"
	.string "caminho.$"

FolcloreRota7_Text_CampIntro:
	.string "Acampei aqui pra ver o céu da\n"
	.string "serra. Bora uma batalha?$"

FolcloreRota7_Text_CampDerrota:
	.string "Vi estrelas, e não foi no céu!$"

FolcloreRota7_Text_CampDepois:
	.string "À noite aparecem Pokémon\n"
	.string "diferentes por aqui.$"

FolcloreRota7_Text_MontIntro:
	.string "Falta pouco pra CIDADE TUPÃ!\n"
	.string "Mas antes, passe por mim!$"

FolcloreRota7_Text_MontDerrota:
	.string "Pode passar, pode passar.$"

FolcloreRota7_Text_MontDepois:
	.string "O líder de lá usa Pokémon\n"
	.string "elétricos. Cuidado com os seus\l"
	.string "voadores e de água!$"
