@ Pokémon: Folclore — Rota 11: canavial até Brasa Alta.

FolcloreRota11_MapScripts::
	.byte 0

FolcloreRota11_EventScript_Cortador::
	trainerbattle_single TRAINER_CALVIN_1, FolcloreRota11_Text_CorIntro, FolcloreRota11_Text_CorDerrota
	msgbox FolcloreRota11_Text_CorDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota11_EventScript_Boiadeiro::
	trainerbattle_single TRAINER_KEIGO, FolcloreRota11_Text_BoiIntro, FolcloreRota11_Text_BoiDerrota
	msgbox FolcloreRota11_Text_BoiDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota11_EventScript_Moca::
	trainerbattle_single TRAINER_RILEY, FolcloreRota11_Text_MocaIntro, FolcloreRota11_Text_MocaDerrota
	msgbox FolcloreRota11_Text_MocaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota11_EventScript_Velho::
	msgbox FolcloreRota11_Text_Velho, MSGBOX_NPC
	end

FolcloreRota11_EventScript_Placa::
	msgbox FolcloreRota11_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota11_Text_Placa:
	.string "ROTA 11 - CANAVIAL\n"
	.string "Norte: BRASA ALTA$"

FolcloreRota11_Text_Velho:
	.string "Lá em BRASA ALTA tem um vulcão\n"
	.string "adormecido, o MONTE BRASA.\p"
	.string "Meu avô dizia que lá dentro dorme\n"
	.string "uma serpente de fogo.\p"
	.string "Quando alguém põe fogo na mata,\n"
	.string "ela acorda...$"

FolcloreRota11_Text_CorIntro:
	.string "Cana cortada, facão afiado e\n"
	.string "Pokémon prontos!$"

FolcloreRota11_Text_CorDerrota:
	.string "Fui cortado!$"

FolcloreRota11_Text_CorDepois:
	.string "No meio do canavial a gente se\n"
	.string "perde fácil.$"

FolcloreRota11_Text_BoiIntro:
	.string "Eiá, boi! Eiá, batalha!$"

FolcloreRota11_Text_BoiDerrota:
	.string "A boiada estourou!$"

FolcloreRota11_Text_BoiDepois:
	.string "O pessoal de BRASA ALTA tá com\n"
	.string "medo do vulcão ultimamente.$"

FolcloreRota11_Text_MocaIntro:
	.string "Vim buscar garapa e achei um\n"
	.string "treinador!$"

FolcloreRota11_Text_MocaDerrota:
	.string "Mais doce que garapa, essa sua\n"
	.string "vitória.$"

FolcloreRota11_Text_MocaDepois:
	.string "O líder de lá é um tal de\n"
	.string "MALASARTES. Cuidado com as\l"
	.string "artimanhas dele!$"
