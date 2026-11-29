@ Pokémon: Folclore — Rota 6 (cerrado): a Caipora mostra o acampamento do Corpo-Seco.

FolcloreRota6_MapScripts::
	.byte 0

FolcloreRota6_EventScript_Caipora::
	lockall
	applymovement LOCALID_FOLCLORE_CAIPORA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FolcloreRota6_Text_Caipora, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_CAIPORA, FolcloreRota6_Movement_CaiporaVai
	waitmovement 0
	removeobject LOCALID_FOLCLORE_CAIPORA
	setflag FLAG_HIDE_FOLCLORE_CAIPORA
	setvar VAR_FOLCLORE_CORPO_SECO, 1
	releaseall
	end

FolcloreRota6_Movement_CaiporaVai:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

FolcloreRota6_EventScript_CaiporaFala::
	msgbox FolcloreRota6_Text_Caipora, MSGBOX_NPC
	end

FolcloreRota6_EventScript_Recruta1::
	trainerbattle_single TRAINER_GRUNT_PETALBURG_WOODS, FolcloreRota6_Text_R1Intro, FolcloreRota6_Text_R1Derrota
	msgbox FolcloreRota6_Text_R1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota6_EventScript_Recruta2::
	trainerbattle_single TRAINER_GRUNT_RUSTURF_TUNNEL, FolcloreRota6_Text_R2Intro, FolcloreRota6_Text_R2Derrota
	msgbox FolcloreRota6_Text_R2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreRota6_EventScript_Chefe::
	lock
	faceplayer
	msgbox FolcloreRota6_Text_ChefeIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SHELLY_WEATHER_INSTITUTE, FolcloreRota6_Text_ChefeDerrota
	msgbox FolcloreRota6_Text_ChefeFoge, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_FOLCLORE_ACAMPAMENTO_OK
	removeobject LOCALID_FOLCLORE_CHEFE_CS
	setvar VAR_FOLCLORE_CORPO_SECO, 2
	addvar VAR_FOLCLORE_PROGRESS, 1
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreRota6_Text_AcampamentoVazio, MSGBOX_DEFAULT
	release
	end

FolcloreRota6_EventScript_Treinadora::
	trainerbattle_single TRAINER_RICK, FolcloreRota6_Text_TIntro, FolcloreRota6_Text_TDerrota
	msgbox FolcloreRota6_Text_TDepois, MSGBOX_AUTOCLOSE
	end

FolcloreRota6_EventScript_Gruta::
	msgbox FolcloreRota6_Text_Gruta, MSGBOX_NPC
	end

FolcloreRota6_EventScript_Placa::
	msgbox FolcloreRota6_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota6_Text_Caipora:
	.string "Uma menina pequena, de cabelo\n"
	.string "vermelho, aparece no meio do mato.\p"
	.string "CAIPORA: Você não é caçador... Que\n"
	.string "bom.\p"
	.string "Homens de roupa escura estão\n"
	.string "secando o rio pra prender a mãe-\l"
	.string "d'água. O acampamento deles fica\l"
	.string "a oeste. Me ajuda!$"

FolcloreRota6_Text_R1Intro:
	.string "Ei! Ninguém entra no acampamento\n"
	.string "do CORPO-SECO!$"

FolcloreRota6_Text_R1Derrota:
	.string "Droga, um estagiário!$"

FolcloreRota6_Text_R1Depois:
	.string "A chefe vai acabar com você.$"

FolcloreRota6_Text_R2Intro:
	.string "O rio vai secar, e a IARA vai ter\n"
	.string "que aparecer!$"

FolcloreRota6_Text_R2Derrota:
	.string "Ai! Isso não estava no plano!$"

FolcloreRota6_Text_R2Depois:
	.string "O DOUTOR não vai gostar disso...$"

FolcloreRota6_Text_ChefeIntro:
	.string "VÂNIA: Uma criança da SCORZA?\p"
	.string "O CORPO-SECO precisa da água desse\n"
	.string "rio pra trazer a IARA até nós.\p"
	.string "Saia do caminho!$"

FolcloreRota6_Text_ChefeDerrota:
	.string "Impossível... Perder pra um\n"
	.string "estagiário!$"

FolcloreRota6_Text_ChefeFoge:
	.string "VÂNIA: Isso não acaba aqui.\n"
	.string "O DOUTOR VAZ vai saber disso!\p"
	.string "Recrutas, desmontem tudo!$"

FolcloreRota6_Text_AcampamentoVazio:
	.string "O CORPO-SECO fugiu, e o rio voltou\n"
	.string "a correr.\p"
	.string "Lá longe, no meio do mato, alguém\n"
	.string "assobia um agradecimento...$"

FolcloreRota6_Text_TIntro:
	.string "Piquenique no cerrado e uma\n"
	.string "batalha de sobremesa!$"

FolcloreRota6_Text_TDerrota:
	.string "Perdi até o lanche!$"

FolcloreRota6_Text_TDepois:
	.string "O cerrado é lindo, né?$"

FolcloreRota6_Text_Gruta:
	.string "Ali fica a GRUTA DO SUMIDOURO.\n"
	.string "É o único caminho pra serra.\p"
	.string "Mas tem gente de roupa escura\n"
	.string "rondando o cerrado... Melhor\l"
	.string "ninguém entrar enquanto eles\l"
	.string "estiverem por aqui.$"

FolcloreRota6_Text_Placa:
	.string "ROTA 6 - CERRADO\n"
	.string "Leste: GRUTA DO SUMIDOURO$"
