@ Pokémon: Folclore — Rota 14: subida da montanha até a Caverna do Mapinguari.

FolcloreRota14_MapScripts::
	.byte 0

FolcloreRota14_EventScript_Placa::
	msgbox FolcloreRota14_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota14_Text_Placa:
	.string "ROTA 14 - MONTANHA\p"
	.string "Sul: ITAPUÃ$"

FolcloreRota14_EventScript_Alpinista::
	trainerbattle_single TRAINER_DAISY, FolcloreRota14_Text_AlpinistaIntro, FolcloreRota14_Text_AlpinistaDerrota
	msgbox FolcloreRota14_Text_AlpinistaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota14_Text_AlpinistaIntro:
	.string "Quanto mais alto, mais forte!$"

FolcloreRota14_Text_AlpinistaDerrota:
	.string "Despenquei!$"

FolcloreRota14_Text_AlpinistaDepois:
	.string "A caverna lá em cima tem um\n"
	.string "dono. E ele é grande.$"

FolcloreRota14_EventScript_Carateca::
	trainerbattle_single TRAINER_ROSE_1, FolcloreRota14_Text_CaratecaIntro, FolcloreRota14_Text_CaratecaDerrota
	msgbox FolcloreRota14_Text_CaratecaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota14_Text_CaratecaIntro:
	.string "Treino na montanha desde\n"
	.string "criança! Hya!$"

FolcloreRota14_Text_CaratecaDerrota:
	.string "Que golpe!$"

FolcloreRota14_Text_CaratecaDepois:
	.string "Dizem que o MAPINGUARI dorme\n"
	.string "de dia e caça de noite.$"
