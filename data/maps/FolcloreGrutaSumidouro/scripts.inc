@ Pokémon: Folclore — Gruta do Sumidouro: caverna entre o cerrado e a serra.
@ Segunda batalha contra o Caio, perto da saída para a Rota 7.

FolcloreGrutaSumidouro_MapScripts::
	.byte 0

FolcloreGrutaSumidouro_EventScript_Caio::
	lockall
	applymovement LOCALID_FOLCLORE_CAIO_GRUTA, Common_Movement_FaceUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_FOLCLORE_CAIO_GRUTA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FolcloreGrutaSumidouro_Text_CaioDesafio, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAY_ROUTE_110_TREECKO, FolcloreGrutaSumidouro_Text_CaioPerdeu
	msgbox FolcloreGrutaSumidouro_Text_CaioDepois, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_CAIO_GRUTA
	setflag FLAG_HIDE_FOLCLORE_CAIO_GRUTA
	setvar VAR_FOLCLORE_CAIO, 2
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	releaseall
	end

FolcloreGrutaSumidouro_EventScript_CaioFala::
	msgbox FolcloreGrutaSumidouro_Text_CaioDesafio, MSGBOX_NPC
	end

FolcloreGrutaSumidouro_EventScript_Trilheiro::
	trainerbattle_single TRAINER_DUSTY_1, FolcloreGrutaSumidouro_Text_TrilheiroIntro, FolcloreGrutaSumidouro_Text_TrilheiroDerrota
	msgbox FolcloreGrutaSumidouro_Text_TrilheiroDepois, MSGBOX_AUTOCLOSE
	end

FolcloreGrutaSumidouro_EventScript_Espeleologo::
	trainerbattle_single TRAINER_DEVAN, FolcloreGrutaSumidouro_Text_EspIntro, FolcloreGrutaSumidouro_Text_EspDerrota
	msgbox FolcloreGrutaSumidouro_Text_EspDepois, MSGBOX_AUTOCLOSE
	end

FolcloreGrutaSumidouro_EventScript_Aventureira::
	trainerbattle_single TRAINER_GERALD, FolcloreGrutaSumidouro_Text_AvIntro, FolcloreGrutaSumidouro_Text_AvDerrota
	msgbox FolcloreGrutaSumidouro_Text_AvDepois, MSGBOX_AUTOCLOSE
	end

FolcloreGrutaSumidouro_EventScript_Item::
	finditem ITEM_SUPER_POTION
	end

FolcloreGrutaSumidouro_EventScript_Placa::
	msgbox FolcloreGrutaSumidouro_Text_Placa, MSGBOX_SIGN
	end

FolcloreGrutaSumidouro_Text_Placa:
	.string "GRUTA DO SUMIDOURO\n"
	.string "Aqui o rio some debaixo da terra.$"

FolcloreGrutaSumidouro_Text_CaioDesafio:
	.string "CAIO: {PLAYER}! Até que enfim!\p"
	.string "Eu soube que você derrubou o\n"
	.string "acampamento do CORPO-SECO sozinho.\p"
	.string "Não vou deixar você sair na frente\n"
	.string "de novo. Bora ver quem treinou\l"
	.string "mais!$"

FolcloreGrutaSumidouro_Text_CaioPerdeu:
	.string "Sério?! De novo?!$"

FolcloreGrutaSumidouro_Text_CaioDepois:
	.string "CAIO: Tá, você é bom. Mas escuta:\p"
	.string "Lá na serra fica a CIDADE TUPÃ.\n"
	.string "Dizem que o CORPO-SECO anda de olho\l"
	.string "na usina de lá.\p"
	.string "Vou na frente avisar o pessoal da\n"
	.string "SCORZA. Te vejo na serra!$"

FolcloreGrutaSumidouro_Text_TrilheiroIntro:
	.string "Escuta o barulho da água correndo\n"
	.string "debaixo da pedra... Que lugar!$"

FolcloreGrutaSumidouro_Text_TrilheiroDerrota:
	.string "Escorreguei na pedra lisa!$"

FolcloreGrutaSumidouro_Text_TrilheiroDepois:
	.string "O rio que some aqui sai lá do\n"
	.string "outro lado da serra.$"

FolcloreGrutaSumidouro_Text_EspIntro:
	.string "Sou espeleólogo. Estudo cavernas\n"
	.string "e os Pokémon que moram nelas!$"

FolcloreGrutaSumidouro_Text_EspDerrota:
	.string "Anotado: perdi.$"

FolcloreGrutaSumidouro_Text_EspDepois:
	.string "Os ZUBAT daqui nunca viram o sol.$"

FolcloreGrutaSumidouro_Text_AvIntro:
	.string "Trouxe lanterna, corda e Pokémon.\n"
	.string "Tô pronta pra tudo!$"

FolcloreGrutaSumidouro_Text_AvDerrota:
	.string "Pra tudo, menos pra você...$"

FolcloreGrutaSumidouro_Text_AvDepois:
	.string "A saída pra serra fica a leste.$"
