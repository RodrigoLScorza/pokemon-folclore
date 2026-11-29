@ Pokémon: Folclore — Rota 17: campos altos até o Planalto das Lendas; última batalha contra o Caio.

FolcloreRota17_MapScripts::
	.byte 0

FolcloreRota17_EventScript_Placa::
	msgbox FolcloreRota17_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota17_Text_Placa:
	.string "ROTA 17 - CAMPOS ALTOS\p"
	.string "Norte: PLANALTO DAS LENDAS$"

FolcloreRota17_EventScript_Veterano::
	trainerbattle_single TRAINER_GWEN, FolcloreRota17_Text_VeteranoIntro, FolcloreRota17_Text_VeteranoDerrota
	msgbox FolcloreRota17_Text_VeteranoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota17_Text_VeteranoIntro:
	.string "Só os melhores chegam até\n"
	.string "aqui!$"

FolcloreRota17_Text_VeteranoDerrota:
	.string "Você é dos melhores.$"

FolcloreRota17_Text_VeteranoDepois:
	.string "A LIGA tem quatro mestres e um\n"
	.string "campeão.$"

FolcloreRota17_EventScript_Veterana::
	trainerbattle_single TRAINER_RICKY_1, FolcloreRota17_Text_VeteranaIntro, FolcloreRota17_Text_VeteranaDerrota
	msgbox FolcloreRota17_Text_VeteranaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota17_Text_VeteranaIntro:
	.string "Treinei dez anos pra chegar na\n"
	.string "LIGA!$"

FolcloreRota17_Text_VeteranaDerrota:
	.string "Mais dez, então...$"

FolcloreRota17_Text_VeteranaDepois:
	.string "Leve muitas poções. Lá dentro\n"
	.string "não tem descanso.$"

FolcloreRota17_EventScript_Mestre::
	trainerbattle_single TRAINER_SIMON, FolcloreRota17_Text_MestreIntro, FolcloreRota17_Text_MestreDerrota
	msgbox FolcloreRota17_Text_MestreDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota17_Text_MestreIntro:
	.string "Um último teste antes do\n"
	.string "PLANALTO!$"

FolcloreRota17_Text_MestreDerrota:
	.string "Aprovado!$"

FolcloreRota17_Text_MestreDepois:
	.string "Vai, campeão. Quer dizer...\n"
	.string "futuro campeão!$"

FolcloreRota17_EventScript_Caio::
	lockall
	applymovement LOCALID_FOLCLORE_CAIO_R17, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	msgbox FolcloreRota17_Text_CaioIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TREECKO, FolcloreRota17_Text_CaioDerrota
	msgbox FolcloreRota17_Text_CaioDepois, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_CAIO_R17
	setflag FLAG_HIDE_FOLCLORE_CAIO_R17
	setvar VAR_FOLCLORE_CAIO, 5
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	releaseall
	end

FolcloreRota17_EventScript_CaioFala::
	msgbox FolcloreRota17_Text_CaioIntro, MSGBOX_NPC
	end

FolcloreRota17_Text_CaioIntro:
	.string "CAIO: {PLAYER}! Te esperei.\n"
	.string "Desde o primeiro dia na\l"
	.string "SCORZA, você está sempre um\l"
	.string "passo na frente.\p"
	.string "Esta é a última vez antes da\n"
	.string "LIGA. Com tudo!$"

FolcloreRota17_Text_CaioDerrota:
	.string "Valeu, {PLAYER}. De verdade.$"

FolcloreRota17_Text_CaioDepois:
	.string "CAIO: Vai lá e ganha essa\n"
	.string "LIGA. Pela SCORZA, por\l"
	.string "Pindorama...\p"
	.string "E por mim, que vou estar\n"
	.string "torcendo!$"
