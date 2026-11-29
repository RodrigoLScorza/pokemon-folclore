@ Pokémon: Folclore — Liga de Pindorama: quatro mestres e a campeã, um salão depois do outro.

FolcloreLiga_MapScripts::
	.byte 0

FolcloreLiga_EventScript_Enfermeira::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_Enfermeira, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	release
	end

FolcloreLiga_Text_Enfermeira:
	.string "Bem-vindo à LIGA! Vou cuidar\n"
	.string "dos seus Pokémon antes do\l"
	.string "desafio.\p"
	.string "Depois daqui, não tem volta!$"

FolcloreLiga_EventScript_Saci::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_SaciIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SIDNEY, FolcloreLiga_Text_SaciDerrota
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_ELITE_1
	setflag FLAG_DEFEATED_ELITE_4_SIDNEY
	fadescreen FADE_FROM_BLACK
	release
	end

FolcloreLiga_Text_SaciIntro:
	.string "Sou o JOCA, primeiro da LIGA.\n"
	.string "Meus Pokémon SOMBRIOS são\l"
	.string "travessos como o SACI.\p"
	.string "Num redemoinho de vento, eles\n"
	.string "somem... e aparecem atrás de\l"
	.string "você!$"

FolcloreLiga_Text_SaciDerrota:
	.string "Fui pego no redemoinho!$"

FolcloreLiga_EventScript_Cuca::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_CucaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_PHOEBE, FolcloreLiga_Text_CucaDerrota
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_ELITE_2
	setflag FLAG_DEFEATED_ELITE_4_PHOEBE
	fadescreen FADE_FROM_BLACK
	release
	end

FolcloreLiga_Text_CucaIntro:
	.string "Sou a DONA CUCA. Meus Pokémon\n"
	.string "VENENOSOS fazem qualquer um\l"
	.string "dormir de medo...\p"
	.string "Dorme, nenê, que a CUCA vem\n"
	.string "pegar!$"

FolcloreLiga_Text_CucaDerrota:
	.string "Ai, perdi o sono!$"

FolcloreLiga_EventScript_Boto::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_BotoIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_GLACIA, FolcloreLiga_Text_BotoDerrota
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_ELITE_3
	setflag FLAG_DEFEATED_ELITE_4_GLACIA
	fadescreen FADE_FROM_BLACK
	release
	end

FolcloreLiga_Text_BotoIntro:
	.string "Sou o BOTO, de chapéu branco.\n"
	.string "Meus Pokémon de ÁGUA encantam\l"
	.string "quem chega perto do rio.\p"
	.string "Vamos ver se você resiste!$"

FolcloreLiga_Text_BotoDerrota:
	.string "Que encanto de batalha!$"

FolcloreLiga_EventScript_Negrinho::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_NegrinhoIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_DRAKE, FolcloreLiga_Text_NegrinhoDerrota
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_ELITE_4
	setflag FLAG_DEFEATED_ELITE_4_DRAKE
	fadescreen FADE_FROM_BLACK
	release
	end

FolcloreLiga_Text_NegrinhoIntro:
	.string "Sou o PASTOR, guardião do\n"
	.string "campo. Meus Pokémon de LUTA\l"
	.string "nunca desistem, como o\l"
	.string "NEGRINHO DO PASTOREIO.\p"
	.string "Último da LIGA antes da\n"
	.string "campeã!$"

FolcloreLiga_Text_NegrinhoDerrota:
	.string "Você mereceu passar.$"

FolcloreLiga_EventScript_Campea::
	lock
	faceplayer
	msgbox FolcloreLiga_Text_CampeaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_WALLACE, FolcloreLiga_Text_CampeaDerrota
	msgbox FolcloreLiga_Text_CampeaDepois, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_DEFEATED_ELITE_4_SIDNEY
	clearflag FLAG_HIDE_FOLCLORE_PAI_2F
	setvar VAR_FOLCLORE_INTRO, 2
	setrespawn HEAL_LOCATION_FOLCLORE_CASA
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	warp MAP_FOLCLORE_CASA_2F, 5, 5
	waitstate
	release
	end

FolcloreLiga_Text_CampeaIntro:
	.string "Sou a ARACI, campeã de\n"
	.string "Pindorama.\p"
	.string "Fiquei sabendo de tudo: a\n"
	.string "usina, o vulcão, o\l"
	.string "santuário... Você protegeu as\l"
	.string "três lendas.\p"
	.string "Agora mostra que também é o\n"
	.string "treinador mais forte da\l"
	.string "região!$"

FolcloreLiga_Text_CampeaDerrota:
	.string "Que batalha! Pindorama tem um\n"
	.string "novo campeão!$"

FolcloreLiga_Text_CampeaDepois:
	.string "ARACI: Parabéns, {PLAYER}!\n"
	.string "Você é o novo campeão de\l"
	.string "Pindorama!\p"
	.string "Agora vá pra casa descansar.\n"
	.string "Você merece.$"
