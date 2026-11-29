@ Pokémon: Folclore — Rota 3 (praia), da saída da Trilha até a Vila Maré.

FolcloreRota3_MapScripts::
	.byte 0

FolcloreRota3_EventScript_Guia::
	lock
	faceplayer
	msgbox FolcloreRota3_Text_GuiaVolta, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreRota3_EventScript_GuiaNao
	closemessage
	warp MAP_FOLCLORE_ROTA_2, 38, 8
	waitstate
	release
	end

FolcloreRota3_EventScript_GuiaNao::
	msgbox FolcloreRota3_Text_GuiaNao, MSGBOX_DEFAULT
	release
	end

FolcloreRota3_EventScript_Pescador::
	msgbox FolcloreRota3_Text_Pescador, MSGBOX_NPC
	end

FolcloreRota3_EventScript_Menino::
	msgbox FolcloreRota3_Text_Menino, MSGBOX_NPC
	end

FolcloreRota3_EventScript_Placa::
	msgbox FolcloreRota3_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota3_Text_GuiaVolta:
	.string "Daqui sai a TRILHA DOS PÉS VIRADOS.\n"
	.string "Quer voltar para a ROTA 2?$"

FolcloreRota3_Text_GuiaNao:
	.string "A VILA MARÉ fica ao sul, seguindo\n"
	.string "a praia.$"

FolcloreRota3_Text_Pescador:
	.string "Pesco aqui faz quarenta anos.\p"
	.string "Esses dias vi uma moça de cabelo\n"
	.string "comprido no mar... Sumiu numa onda!$"

FolcloreRota3_Text_Menino:
	.string "O mato da praia tem Pokémon de\n"
	.string "água e uns pássaros bem bravos!$"

FolcloreRota3_Text_Placa:
	.string "ROTA 3\n"
	.string "Sul: VILA MARÉ$"
@ --- pós-jogo ---
FolcloreRota3_EventScript_Barqueiro::
	lock
	faceplayer
	msgbox FolcloreRota3_Text_Barqueiro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreRota3_EventScript_BarqueiroNao
	closemessage
	warp MAP_FOLCLORE_ILHA_GRANDE, 14, 19
	waitstate
	release
	end

FolcloreRota3_EventScript_BarqueiroNao::
	release
	end

FolcloreRota3_Text_Barqueiro:
	.string "Quer ir pra ILHA GRANDE? Lá\n"
	.string "tem praia, mergulho e Pokémon\l"
	.string "de água raros!$"
