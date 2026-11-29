@ Pokémon: Folclore — Rota 13: dunas com tempestade de areia, até Itapuã.

FolcloreRota13_MapScripts::
	.byte 0

FolcloreRota13_EventScript_Placa::
	msgbox FolcloreRota13_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota13_Text_Placa:
	.string "ROTA 13 - DUNAS\p"
	.string "Norte: ITAPUÃ$"

FolcloreRota13_EventScript_Surfista::
	trainerbattle_single TRAINER_MARCEL, FolcloreRota13_Text_SurfistaIntro, FolcloreRota13_Text_SurfistaDerrota
	msgbox FolcloreRota13_Text_SurfistaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota13_Text_SurfistaIntro:
	.string "Areia no olho e batalha no\n"
	.string "coração!$"

FolcloreRota13_Text_SurfistaDerrota:
	.string "Levei um caldo!$"

FolcloreRota13_Text_SurfistaDepois:
	.string "Em ITAPUÃ o líder usa Pokémon\n"
	.string "de pedra.$"

FolcloreRota13_EventScript_Pescadora::
	trainerbattle_single TRAINER_ALBERTO, FolcloreRota13_Text_PescadoraIntro, FolcloreRota13_Text_PescadoraDerrota
	msgbox FolcloreRota13_Text_PescadoraDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota13_Text_PescadoraIntro:
	.string "A tempestade de areia não me\n"
	.string "para!$"

FolcloreRota13_Text_PescadoraDerrota:
	.string "Parou, sim...$"

FolcloreRota13_Text_PescadoraDepois:
	.string "Pokémon de PEDRA e TERRA não\n"
	.string "sentem a areia.$"

FolcloreRota13_EventScript_Andarilho::
	trainerbattle_single TRAINER_ED, FolcloreRota13_Text_AndarilhoIntro, FolcloreRota13_Text_AndarilhoDerrota
	msgbox FolcloreRota13_Text_AndarilhoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota13_Text_AndarilhoIntro:
	.string "Atravessei o deserto todo\n"
	.string "atrás de um desafio!$"

FolcloreRota13_Text_AndarilhoDerrota:
	.string "Achei e perdi.$"

FolcloreRota13_Text_AndarilhoDepois:
	.string "Bebe água! Aqui o sol não\n"
	.string "perdoa.$"
