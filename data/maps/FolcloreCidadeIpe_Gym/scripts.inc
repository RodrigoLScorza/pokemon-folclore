@ Pokémon: Folclore — ginásio 1 (Voador), líder Iracema, na Cidade Ipê.

FolcloreCidadeIpe_Gym_MapScripts::
	.byte 0

FolcloreCidadeIpe_Gym_EventScript_Lider::
	trainerbattle_single TRAINER_BRAWLY_1, FolcloreCidadeIpe_Gym_Text_LiderIntro, FolcloreCidadeIpe_Gym_Text_LiderDerrota, FolcloreCidadeIpe_Gym_EventScript_LiderVencido, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_BULK_UP, FolcloreCidadeIpe_Gym_EventScript_DarTM
	msgbox FolcloreCidadeIpe_Gym_Text_LiderDepois, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeIpe_Gym_EventScript_LiderVencido::
	message FolcloreCidadeIpe_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreCidadeIpe_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_DEWFORD_GYM
	setflag FLAG_BADGE02_GET
	addvar VAR_FOLCLORE_PROGRESS, 1
	setvar VAR_0x8008, 2
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_BULK_UP
	setflag FLAG_RECEIVED_TM_BULK_UP
	msgbox FolcloreCidadeIpe_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeIpe_Gym_EventScript_DarTM::
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_BULK_UP
	msgbox FolcloreCidadeIpe_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeIpe_Gym_Text_LiderIntro:
	.string "Eu sou IRACEMA, líder do\n"
	.string "ginásio da CIDADE IPÊ!\p"
	.string "Meus Pokémon voam com o vento\n"
	.string "do mar desde que eu era\l"
	.string "pequena.\p"
	.string "Quer a insígnia? Então mostre\n"
	.string "que aguenta uma rajada!$"

FolcloreCidadeIpe_Gym_Text_LiderDerrota:
	.string "Que vento forte o seu! Você me\n"
	.string "derrubou.$"

FolcloreCidadeIpe_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "BRISA da IRACEMA.$"

FolcloreCidadeIpe_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA BRISA, os\n"
	.string "Pokémon até o nível 30 te\l"
	.string "obedecem.\p"
	.string "E leve também esta MÁQUINA\n"
	.string "TÉCNICA.$"

FolcloreCidadeIpe_Gym_Text_ExplicaTM:
	.string "É o FORTALECER. Ele aumenta o\n"
	.string "Ataque e a Defesa de quem usa.\p"
	.string "Agora a SCORZA libera o seu\n"
	.string "estágio de campo. Boa viagem!$"

FolcloreCidadeIpe_Gym_Text_LiderDepois:
	.string "Os ventos de Pindorama vão te\n"
	.string "levar longe.$"

FolcloreCidadeIpe_Gym_EventScript_Guia::
	msgbox FolcloreCidadeIpe_Gym_Text_Guia, MSGBOX_NPC
	end

FolcloreCidadeIpe_Gym_Text_Guia:
	.string "E aí, {PLAYER}! Pronto para o\n"
	.string "primeiro ginásio?\p"
	.string "A IRACEMA treina Pokémon\n"
	.string "VOADORES. ELÉTRICO e PEDRA vão\l"
	.string "bem contra eles!$"

FolcloreCidadeIpe_Gym_EventScript_Bia::
	trainerbattle_single TRAINER_JOCELYN, FolcloreCidadeIpe_Gym_Text_BiaIntro, FolcloreCidadeIpe_Gym_Text_BiaDerrota
	msgbox FolcloreCidadeIpe_Gym_Text_BiaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeIpe_Gym_Text_BiaIntro:
	.string "Meus pássaros voam mais rápido\n"
	.string "que você!$"

FolcloreCidadeIpe_Gym_Text_BiaDerrota:
	.string "Caí do galho!$"

FolcloreCidadeIpe_Gym_Text_BiaDepois:
	.string "Siga pelas pontas das colunas.$"

FolcloreCidadeIpe_Gym_EventScript_Joca::
	trainerbattle_single TRAINER_TAKAO, FolcloreCidadeIpe_Gym_Text_JocaIntro, FolcloreCidadeIpe_Gym_Text_JocaDerrota
	msgbox FolcloreCidadeIpe_Gym_Text_JocaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeIpe_Gym_Text_JocaIntro:
	.string "O vento está a meu favor!$"

FolcloreCidadeIpe_Gym_Text_JocaDerrota:
	.string "Mudou o vento...$"

FolcloreCidadeIpe_Gym_Text_JocaDepois:
	.string "A IRACEMA nunca perdeu uma\n"
	.string "rajada.$"

FolcloreCidadeIpe_Gym_EventScript_Beto::
	trainerbattle_single TRAINER_BRENDEN, FolcloreCidadeIpe_Gym_Text_BetoIntro, FolcloreCidadeIpe_Gym_Text_BetoDerrota
	msgbox FolcloreCidadeIpe_Gym_Text_BetoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeIpe_Gym_Text_BetoIntro:
	.string "Último antes da líder! Voa,\n"
	.string "voa!$"

FolcloreCidadeIpe_Gym_Text_BetoDerrota:
	.string "Pousei...$"

FolcloreCidadeIpe_Gym_Text_BetoDepois:
	.string "Boa sorte com a IRACEMA!$"
