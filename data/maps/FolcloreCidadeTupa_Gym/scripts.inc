@ Pokémon: Folclore — ginásio 4 (Elétrico), líder Aruã, na Cidade Tupã.

FolcloreCidadeTupa_Gym_MapScripts::
	.byte 0

FolcloreCidadeTupa_Gym_EventScript_Arua::
	trainerbattle_single TRAINER_FLANNERY_1, FolcloreCidadeTupa_Gym_Text_AruaIntro, FolcloreCidadeTupa_Gym_Text_AruaDerrota, FolcloreCidadeTupa_Gym_EventScript_AruaVencido, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, FolcloreCidadeTupa_Gym_EventScript_DarTM
	msgbox FolcloreCidadeTupa_Gym_Text_AruaDepois, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeTupa_Gym_EventScript_AruaVencido::
	message FolcloreCidadeTupa_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreCidadeTupa_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_LAVARIDGE_GYM
	setflag FLAG_BADGE04_GET
	addvar VAR_FOLCLORE_PROGRESS, 1
	setvar VAR_0x8008, 4
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_SHOCK_WAVE
	setflag FLAG_RECEIVED_TM_OVERHEAT
	msgbox FolcloreCidadeTupa_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeTupa_Gym_EventScript_DarTM::
	giveitem ITEM_TM_SHOCK_WAVE
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_OVERHEAT
	msgbox FolcloreCidadeTupa_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreCidadeTupa_Gym_EventScript_Faisca::
	trainerbattle_single TRAINER_COLE, FolcloreCidadeTupa_Gym_Text_FaiscaIntro, FolcloreCidadeTupa_Gym_Text_FaiscaDerrota
	msgbox FolcloreCidadeTupa_Gym_Text_FaiscaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeTupa_Gym_EventScript_Volt::
	trainerbattle_single TRAINER_AXLE, FolcloreCidadeTupa_Gym_Text_VoltIntro, FolcloreCidadeTupa_Gym_Text_VoltDerrota
	msgbox FolcloreCidadeTupa_Gym_Text_VoltDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeTupa_Gym_EventScript_Trovao::
	trainerbattle_single TRAINER_KEEGAN, FolcloreCidadeTupa_Gym_Text_TrovaoIntro, FolcloreCidadeTupa_Gym_Text_TrovaoDerrota
	msgbox FolcloreCidadeTupa_Gym_Text_TrovaoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreCidadeTupa_Gym_EventScript_Guia::
	msgbox FolcloreCidadeTupa_Gym_Text_Guia, MSGBOX_NPC
	end

FolcloreCidadeTupa_Gym_Text_Guia:
	.string "E aí, {PLAYER}! O ARUÃ usa Pokémon\n"
	.string "elétricos.\p"
	.string "TERRA é a melhor resposta: choque\n"
	.string "nenhum passa por ela. Planta e\l"
	.string "Dragão também aguentam bem.$"

FolcloreCidadeTupa_Gym_Text_AruaIntro:
	.string "Sou o ARUÃ. Cresci ouvindo o\n"
	.string "trovão desta serra.\p"
	.string "Meus Pokémon carregam a força de\n"
	.string "TUPÃ. Será que você aguenta o\l"
	.string "choque?$"

FolcloreCidadeTupa_Gym_Text_AruaDerrota:
	.string "Que raio de batalha! Você venceu!$"

FolcloreCidadeTupa_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "TROVÃO do ARUÃ.$"

FolcloreCidadeTupa_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA TROVÃO, os\n"
	.string "Pokémon que você trocar até o\l"
	.string "nível 50 obedecem.\p"
	.string "Leva isto também.$"

FolcloreCidadeTupa_Gym_Text_ExplicaTM:
	.string "É o ONDA DE CHOQUE. Ele nunca\n"
	.string "erra o alvo!\p"
	.string "Ah, e fica atento: o CORPO-SECO\n"
	.string "anda rondando a usina lá de cima.\l"
	.string "Quando a estrada abrir, a serra vai\l"
	.string "precisar de você.$"

FolcloreCidadeTupa_Gym_Text_AruaDepois:
	.string "Quando o céu ronca, lembra de\n"
	.string "mim!$"

FolcloreCidadeTupa_Gym_Text_FaiscaIntro:
	.string "Bzzzt! Você vai tomar um choque!$"

FolcloreCidadeTupa_Gym_Text_FaiscaDerrota:
	.string "Fiquei sem bateria!$"

FolcloreCidadeTupa_Gym_Text_FaiscaDepois:
	.string "Siga as colunas, que elas te\n"
	.string "levam até o ARUÃ.$"

FolcloreCidadeTupa_Gym_Text_VoltIntro:
	.string "Duzentos e vinte volts de\n"
	.string "vontade de vencer!$"

FolcloreCidadeTupa_Gym_Text_VoltDerrota:
	.string "Queimou o fusível!$"

FolcloreCidadeTupa_Gym_Text_VoltDepois:
	.string "Pokémon de TERRA são o meu\n"
	.string "pesadelo.$"

FolcloreCidadeTupa_Gym_Text_TrovaoIntro:
	.string "Último antes do líder! Mostra o\n"
	.string "que você tem!$"

FolcloreCidadeTupa_Gym_Text_TrovaoDerrota:
	.string "Fui atingido em cheio!$"

FolcloreCidadeTupa_Gym_Text_TrovaoDepois:
	.string "O ARUÃ não vai pegar leve.$"
