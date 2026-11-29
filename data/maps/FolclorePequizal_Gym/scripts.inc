@ Pokémon: Folclore — ginásio 3 (Inseto), líder Tião, no Pequizal.

FolclorePequizal_Gym_MapScripts::
	.byte 0

FolclorePequizal_Gym_EventScript_Tiao::
	trainerbattle_single TRAINER_WATTSON_1, FolclorePequizal_Gym_Text_TiaoIntro, FolclorePequizal_Gym_Text_TiaoDerrota, FolclorePequizal_Gym_EventScript_TiaoVencido, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_SHOCK_WAVE, FolclorePequizal_Gym_EventScript_DarTM
	msgbox FolclorePequizal_Gym_Text_TiaoDepois, MSGBOX_DEFAULT
	release
	end

FolclorePequizal_Gym_EventScript_TiaoVencido::
	message FolclorePequizal_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolclorePequizal_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_MAUVILLE_GYM
	setflag FLAG_BADGE03_GET
	setvar VAR_0x8008, 3
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_BULLET_SEED
	setflag FLAG_RECEIVED_TM_SHOCK_WAVE
	msgbox FolclorePequizal_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolclorePequizal_Gym_EventScript_DarTM::
	giveitem ITEM_TM_BULLET_SEED
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_SHOCK_WAVE
	msgbox FolclorePequizal_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolclorePequizal_Gym_EventScript_Ze::
	trainerbattle_single TRAINER_KIRK, FolclorePequizal_Gym_Text_ZeIntro, FolclorePequizal_Gym_Text_ZeDerrota
	msgbox FolclorePequizal_Gym_Text_ZeDepois, MSGBOX_AUTOCLOSE
	end

FolclorePequizal_Gym_EventScript_Bentinho::
	trainerbattle_single TRAINER_SHAWN, FolclorePequizal_Gym_Text_BentinhoIntro, FolclorePequizal_Gym_Text_BentinhoDerrota
	msgbox FolclorePequizal_Gym_Text_BentinhoDepois, MSGBOX_AUTOCLOSE
	end

FolclorePequizal_Gym_EventScript_Juca::
	trainerbattle_single TRAINER_BEN, FolclorePequizal_Gym_Text_JucaIntro, FolclorePequizal_Gym_Text_JucaDerrota
	msgbox FolclorePequizal_Gym_Text_JucaDepois, MSGBOX_AUTOCLOSE
	end

FolclorePequizal_Gym_EventScript_Guia::
	msgbox FolclorePequizal_Gym_Text_Guia, MSGBOX_NPC
	end

FolclorePequizal_Gym_Text_Guia:
	.string "E aí, {PLAYER}! O TIÃO cria Pokémon\n"
	.string "inseto.\p"
	.string "Contra eles, use FOGO, VOADOR ou\n"
	.string "PEDRA. E siga as colunas até o fundo!$"

FolclorePequizal_Gym_Text_TiaoIntro:
	.string "Oi, sô! Eu sou o TIÃO.\p"
	.string "Inseto parece pequeno, mas é ele\n"
	.string "que segura o cerrado de pé.\p"
	.string "Vamo ver se você respeita os\n"
	.string "pequenos!$"

FolclorePequizal_Gym_Text_TiaoDerrota:
	.string "Uai! Você é bom mesmo!$"

FolclorePequizal_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "CASULO do TIÃO.$"

FolclorePequizal_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA CASULO, o guarda\n"
	.string "deixa você seguir pro cerrado.\p"
	.string "Leva isto também, sô.$"

FolclorePequizal_Gym_Text_ExplicaTM:
	.string "É a RAJADA DE SEMENTES. Acerta de\n"
	.string "duas a cinco vezes!$"

FolclorePequizal_Gym_Text_TiaoDepois:
	.string "Tem gente estranha acampada no\n"
	.string "cerrado. Os bichos andam\l"
	.string "assustados...\p"
	.string "Se a CAIPORA aparecer pra você,\n"
	.string "siga ela.$"

FolclorePequizal_Gym_Text_ZeIntro:
	.string "Meu casulo vai virar borboleta!$"

FolclorePequizal_Gym_Text_ZeDerrota:
	.string "Ainda não deu tempo...$"

FolclorePequizal_Gym_Text_ZeDepois:
	.string "Um dia ele evolui!$"

FolclorePequizal_Gym_Text_BentinhoIntro:
	.string "Bzzz! Você caiu na minha teia!$"

FolclorePequizal_Gym_Text_BentinhoDerrota:
	.string "A teia rasgou!$"

FolclorePequizal_Gym_Text_BentinhoDepois:
	.string "O TIÃO está no fundo. Boa sorte!$"

FolclorePequizal_Gym_Text_JucaIntro:
	.string "Última parada antes do TIÃO!$"

FolclorePequizal_Gym_Text_JucaDerrota:
	.string "Pode passar...$"

FolclorePequizal_Gym_Text_JucaDepois:
	.string "Você vai longe, hein!$"
