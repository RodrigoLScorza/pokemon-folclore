@ Pokémon: Folclore — Rota 12: caatinga. O Monte Brasa fica ao lado; terceira batalha contra o Caio.

FolcloreRota12_MapScripts::
	.byte 0

FolcloreRota12_EventScript_Placa::
	msgbox FolcloreRota12_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota12_Text_Placa:
	.string "ROTA 12 - CAATINGA\p"
	.string "Sul: BRASA ALTA. Ao leste:\n"
	.string "MONTE BRASA.$"

FolcloreRota12_EventScript_Bloqueio::
	msgbox FolcloreRota12_Text_Bloqueio, MSGBOX_NPC
	end

FolcloreRota12_Text_Bloqueio:
	.string "Daqui ninguém passa! O chefe\n"
	.string "está acordando a serpente de\l"
	.string "fogo lá no vulcão!$"

FolcloreRota12_EventScript_Vaqueira::
	trainerbattle_single TRAINER_SAWYER_1, FolcloreRota12_Text_VaqueiraIntro, FolcloreRota12_Text_VaqueiraDerrota
	msgbox FolcloreRota12_Text_VaqueiraDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota12_Text_VaqueiraIntro:
	.string "Na caatinga só sobrevive quem\n"
	.string "é forte!$"

FolcloreRota12_Text_VaqueiraDerrota:
	.string "Murchei...$"

FolcloreRota12_Text_VaqueiraDepois:
	.string "O MONTE BRASA está roncando\n"
	.string "desde ontem.$"

FolcloreRota12_EventScript_Sertanejo::
	trainerbattle_single TRAINER_GABRIELLE_1, FolcloreRota12_Text_SertanejoIntro, FolcloreRota12_Text_SertanejoDerrota
	msgbox FolcloreRota12_Text_SertanejoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota12_Text_SertanejoIntro:
	.string "Sol de rachar e batalha pra\n"
	.string "esquentar!$"

FolcloreRota12_Text_SertanejoDerrota:
	.string "Que calor de derrota!$"

FolcloreRota12_Text_SertanejoDepois:
	.string "Tem gente de roupa escura\n"
	.string "subindo o vulcão.$"

FolcloreRota12_EventScript_Caio::
	lockall
	applymovement LOCALID_FOLCLORE_CAIO_R12, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	msgbox FolcloreRota12_Text_CaioIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAY_ROUTE_119_TREECKO, FolcloreRota12_Text_CaioDerrota
	msgbox FolcloreRota12_Text_CaioDepois, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_CAIO_R12
	setflag FLAG_HIDE_FOLCLORE_CAIO_R12
	setvar VAR_FOLCLORE_CAIO, 3
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	releaseall
	end

FolcloreRota12_EventScript_CaioFala::
	msgbox FolcloreRota12_Text_CaioIntro, MSGBOX_NPC
	end

FolcloreRota12_Text_CaioIntro:
	.string "CAIO: {PLAYER}! Você acalmou o\n"
	.string "BOITATÁ?! Todo mundo está\l"
	.string "falando disso!\p"
	.string "Mas a batalha de hoje é minha.\n"
	.string "Eu treinei na caatinga\l"
	.string "inteirinha!$"

FolcloreRota12_Text_CaioDerrota:
	.string "Ainda não foi dessa vez...$"

FolcloreRota12_Text_CaioDepois:
	.string "CAIO: Tá bom, tá bom. Você é o\n"
	.string "melhor estagiário da SCORZA.\p"
	.string "Mas eu vou chegar na LIGA\n"
	.string "antes de você! Te vejo em\l"
	.string "ITAPUÃ!$"
