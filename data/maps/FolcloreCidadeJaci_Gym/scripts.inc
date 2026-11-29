FolcloreCidadeJaci_Gym_MapScripts::
	.byte 0

FolcloreCidadeJaci_Gym_EventScript_Lider::
	trainerbattle_single TRAINER_JUAN_1, FolcloreCidadeJaci_Gym_Text_LiderIntro, FolcloreCidadeJaci_Gym_Text_LiderDerrota, FolcloreCidadeJaci_Gym_EventScript_LiderVencido, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_WATER_PULSE, FolcloreCidadeJaci_Gym_EventScript_DarTM
	msgbox FolcloreCidadeJaci_Gym_Text_LiderDepois, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeJaci_Gym_EventScript_LiderVencido::
	message FolcloreCidadeJaci_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreCidadeJaci_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	addvar VAR_FOLCLORE_PROGRESS, 1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_DRAGON_CLAW
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	msgbox FolcloreCidadeJaci_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeJaci_Gym_EventScript_DarTM::
	giveitem ITEM_TM_DRAGON_CLAW
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	msgbox FolcloreCidadeJaci_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeJaci_Gym_Text_LiderIntro:
	.string "Sou o CAUÃ. Meu avô me ensinou\n"
	.string "a ouvir a COBRA GRANDE no rio.\p"
	.string "Meus dragões são o último muro\n"
	.string "antes da LIGA. Mostre que você\l"
	.string "merece passar!$"

FolcloreCidadeJaci_Gym_Text_LiderDerrota:
	.string "Os dragões se curvam pra você.$"

FolcloreCidadeJaci_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "LUA do CAUÃ.$"

FolcloreCidadeJaci_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA LUA, todos os\n"
	.string "Pokémon te obedecem. Agora\l"
	.string "você pode ir pra LIGA!\p"
	.string "Leva isto também.$"

FolcloreCidadeJaci_Gym_Text_ExplicaTM:
	.string "É a GARRA DE DRAGÃO. Um golpe\n"
	.string "forte e certeiro.\p"
	.string "E corre: o CORPO-SECO bloqueou\n"
	.string "o rio do SANTUÁRIO. A IARA\l"
	.string "corre perigo!$"

FolcloreCidadeJaci_Gym_Text_LiderDepois:
	.string "Que a lua ilumine seu caminho.$"

FolcloreCidadeJaci_Gym_EventScript_Guia::
	msgbox FolcloreCidadeJaci_Gym_Text_Guia, MSGBOX_NPC
	end

FolcloreCidadeJaci_Gym_Text_Guia:
	.string "E aí, {PLAYER}! O CAUÃ usa\n"
	.string "DRAGÕES.\p"
	.string "GELO, FADA e o próprio DRAGÃO\n"
	.string "são o caminho!$"

FolcloreCidadeJaci_Gym_EventScript_Domadora::
	trainerbattle_single TRAINER_GABBY_AND_TY_1, FolcloreCidadeJaci_Gym_Text_DomadoraIntro, FolcloreCidadeJaci_Gym_Text_DomadoraDerrota
	msgbox FolcloreCidadeJaci_Gym_Text_DomadoraDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeJaci_Gym_Text_DomadoraIntro:
	.string "Meu dragão cospe fogo e eu\n"
	.string "cuspo desafio!$"

FolcloreCidadeJaci_Gym_Text_DomadoraDerrota:
	.string "Fiquei sem fôlego!$"

FolcloreCidadeJaci_Gym_Text_DomadoraDepois:
	.string "O CAUÃ treina na beira do rio.$"

FolcloreCidadeJaci_Gym_EventScript_Cacador::
	trainerbattle_single TRAINER_LOLA_1, FolcloreCidadeJaci_Gym_Text_CacadorIntro, FolcloreCidadeJaci_Gym_Text_CacadorDerrota
	msgbox FolcloreCidadeJaci_Gym_Text_CacadorDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeJaci_Gym_Text_CacadorIntro:
	.string "Já vi a COBRA GRANDE no rio.\n"
	.string "Nada me assusta!$"

FolcloreCidadeJaci_Gym_Text_CacadorDerrota:
	.string "Isso assustou.$"

FolcloreCidadeJaci_Gym_Text_CacadorDepois:
	.string "Gelo, gelo, gelo!$"

FolcloreCidadeJaci_Gym_EventScript_Lanceiro::
	trainerbattle_single TRAINER_AUSTINA, FolcloreCidadeJaci_Gym_Text_LanceiroIntro, FolcloreCidadeJaci_Gym_Text_LanceiroDerrota
	msgbox FolcloreCidadeJaci_Gym_Text_LanceiroDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeJaci_Gym_Text_LanceiroIntro:
	.string "O último guardião antes do\n"
	.string "CAUÃ!$"

FolcloreCidadeJaci_Gym_Text_LanceiroDerrota:
	.string "Quebrou a lança!$"

FolcloreCidadeJaci_Gym_Text_LanceiroDepois:
	.string "Vai, o mestre te espera.$"
