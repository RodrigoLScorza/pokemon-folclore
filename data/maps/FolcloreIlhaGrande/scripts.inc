@ Pokémon: Folclore — Ilha Grande (área opcional): praias e Pokémon de água; Kyogre e Lugia depois da Liga.

FolcloreIlhaGrande_MapScripts::
	.byte 0

FolcloreIlhaGrande_EventScript_Barqueiro::
	lock
	faceplayer
	msgbox FolcloreIlhaGrande_Text_Barqueiro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreIlhaGrande_EventScript_BarqueiroNao
	closemessage
	warp MAP_FOLCLORE_ROTA_3, 20, 13
	waitstate
	release
	end

FolcloreIlhaGrande_EventScript_BarqueiroNao::
	release
	end

FolcloreIlhaGrande_Text_Barqueiro:
	.string "Quer voltar pra ROTA 3?$"

FolcloreIlhaGrande_EventScript_Mergulhador::
	trainerbattle_single TRAINER_PARKER, FolcloreIlhaGrande_Text_MergulhadorIntro, FolcloreIlhaGrande_Text_MergulhadorDerrota
	msgbox FolcloreIlhaGrande_Text_MergulhadorDepois, MSGBOX_AUTOCLOSE
	end

FolcloreIlhaGrande_Text_MergulhadorIntro:
	.string "Mergulhei até o fundo e achei\n"
	.string "um treinador!$"

FolcloreIlhaGrande_Text_MergulhadorDerrota:
	.string "Afoguei a vitória.$"

FolcloreIlhaGrande_Text_MergulhadorDepois:
	.string "Nas tempestades, dizem que\n"
	.string "algo enorme nada perto da\l"
	.string "ilha.$"

FolcloreIlhaGrande_EventScript_Banhista::
	trainerbattle_single TRAINER_GEORGE, FolcloreIlhaGrande_Text_BanhistaIntro, FolcloreIlhaGrande_Text_BanhistaDerrota
	msgbox FolcloreIlhaGrande_Text_BanhistaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreIlhaGrande_Text_BanhistaIntro:
	.string "Sol, mar e batalha!$"

FolcloreIlhaGrande_Text_BanhistaDerrota:
	.string "Torrei no sol.$"

FolcloreIlhaGrande_Text_BanhistaDepois:
	.string "Que lugar lindo, né?$"
