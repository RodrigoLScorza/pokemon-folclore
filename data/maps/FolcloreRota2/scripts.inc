@ Pokémon: Folclore — Rota 2 (bosque): primeira batalha contra o Caio e entrada da Trilha.

FolcloreRota2_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreRota2_OnTransition
	.byte 0

@ Caio, o outro estagiário, desafia o jogador na entrada da rota.
FolcloreRota2_EventScript_Caio::
	lockall
	applymovement LOCALID_FOLCLORE_CAIO, Common_Movement_FaceLeft
	waitmovement 0
	goto_if_unset FLAG_SYS_POKEMON_GET, FolcloreRota2_EventScript_CaioSemPokemon
	playse SE_PIN
	applymovement LOCALID_FOLCLORE_CAIO, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FolcloreRota2_Text_CaioDesafio, MSGBOX_DEFAULT
	closemessage
	switch VAR_STARTER_MON
	case 1, FolcloreRota2_EventScript_CaioBatalhaFogo
	case 2, FolcloreRota2_EventScript_CaioBatalhaAgua
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_TREECKO, FolcloreRota2_Text_CaioPerdeu
	goto FolcloreRota2_EventScript_CaioDepois

FolcloreRota2_EventScript_CaioBatalhaFogo::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_TORCHIC, FolcloreRota2_Text_CaioPerdeu
	goto FolcloreRota2_EventScript_CaioDepois

FolcloreRota2_EventScript_CaioBatalhaAgua::
	trainerbattle_no_intro TRAINER_MAY_ROUTE_103_MUDKIP, FolcloreRota2_Text_CaioPerdeu
	goto FolcloreRota2_EventScript_CaioDepois

FolcloreRota2_EventScript_CaioDepois::
	msgbox FolcloreRota2_Text_CaioVaiNaFrente, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOLCLORE_CAIO, FolcloreRota2_Movement_CaioVai
	waitmovement 0
	removeobject LOCALID_FOLCLORE_CAIO
	setflag FLAG_HIDE_FOLCLORE_CAIO_ROTA2
	setvar VAR_FOLCLORE_CAIO, 1
	releaseall
	end

FolcloreRota2_EventScript_CaioSemPokemon::
	msgbox FolcloreRota2_Text_CaioSemPokemon, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	releaseall
	end

FolcloreRota2_Movement_CaioVai:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

FolcloreRota2_EventScript_CaioFala::
	msgbox FolcloreRota2_Text_CaioVaiNaFrente, MSGBOX_NPC
	end

@ Guia da Trilha dos Pés Virados. Quem chega ao fim sai na praia (Rota 3).
FolcloreRota2_EventScript_Guia::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_POKEMON_GET, FolcloreRota2_EventScript_GuiaSemPokemon
	goto_if_set FLAG_FOLCLORE_TRILHA_OK, FolcloreRota2_EventScript_GuiaAtalho
	msgbox FolcloreRota2_Text_GuiaPergunta, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreRota2_EventScript_GuiaNao
	msgbox FolcloreRota2_Text_GuiaVai, MSGBOX_DEFAULT
	closemessage
	special StartFolcloreTestDungeon
	waitstate
	goto_if_eq VAR_RESULT, TRUE, FolcloreRota2_EventScript_TrilhaVencida
	msgbox FolcloreRota2_Text_GuiaVoltou, MSGBOX_DEFAULT
	release
	end

FolcloreRota2_EventScript_TrilhaVencida::
	setflag FLAG_FOLCLORE_TRILHA_OK
	addvar VAR_FOLCLORE_PROGRESS, 1
	msgbox FolcloreRota2_Text_GuiaPraia, MSGBOX_DEFAULT
	closemessage
	warp MAP_FOLCLORE_ROTA_3, 14, 4
	waitstate
	release
	end

FolcloreRota2_EventScript_GuiaAtalho::
	msgbox FolcloreRota2_Text_GuiaAtalho, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FolcloreRota2_EventScript_GuiaNao
	closemessage
	warp MAP_FOLCLORE_ROTA_3, 14, 4
	waitstate
	release
	end

FolcloreRota2_EventScript_GuiaSemPokemon::
	msgbox FolcloreRota2_Text_GuiaSemPokemon, MSGBOX_DEFAULT
	release
	end

FolcloreRota2_EventScript_GuiaNao::
	msgbox FolcloreRota2_Text_GuiaNao, MSGBOX_DEFAULT
	release
	end

FolcloreRota2_EventScript_Assistente::
	msgbox FolcloreRota2_Text_Assistente, MSGBOX_NPC
	end

FolcloreRota2_EventScript_Menino::
	msgbox FolcloreRota2_Text_Menino, MSGBOX_NPC
	end

FolcloreRota2_EventScript_Placa::
	msgbox FolcloreRota2_Text_Placa, MSGBOX_SIGN
	end

FolcloreRota2_Text_CaioSemPokemon:
	.string "???: Ei, você não é o estagiário\n"
	.string "novo? Sem Pokémon não dá pra\l"
	.string "passar. Vai na SCORZA primeiro!$"

FolcloreRota2_Text_CaioDesafio:
	.string "Ei! Você é {PLAYER}, da SCORZA?\n"
	.string "Eu sou o CAIO, também sou estagiário!\p"
	.string "Escolhi o meu Pokémon pensando\n"
	.string "no seu, sabia?\p"
	.string "Vamos ver quem treinou melhor!$"

FolcloreRota2_Text_CaioPerdeu:
	.string "Perdi?! Tá, foi sorte de\n"
	.string "principiante...$"

FolcloreRota2_Text_CaioVaiNaFrente:
	.string "CAIO: Vou na frente pra TRILHA DOS\n"
	.string "PÉS VIRADOS. A gente se vê, {PLAYER}!$"

FolcloreRota2_Text_GuiaSemPokemon:
	.string "Sou o guia da TRILHA DOS PÉS\n"
	.string "VIRADOS. Sem um Pokémon, não levo\l"
	.string "ninguém. Passe na SCORZA primeiro.$"

FolcloreRota2_Text_GuiaPergunta:
	.string "Sou o guia da TRILHA DOS PÉS\n"
	.string "VIRADOS. Do outro lado fica a praia\l"
	.string "e a VILA MARÉ.\p"
	.string "São três andares de mata fechada.\n"
	.string "Quer atravessar?$"

FolcloreRota2_Text_GuiaVai:
	.string "Boa sorte! E se vir pegadas\n"
	.string "andando ao contrário, não siga.$"

FolcloreRota2_Text_GuiaVoltou:
	.string "Voltou antes do fim? Sem problema.\n"
	.string "A mata espera você.$"

FolcloreRota2_Text_GuiaPraia:
	.string "Você atravessou a trilha inteira!\n"
	.string "A praia fica logo ali.$"

FolcloreRota2_Text_GuiaAtalho:
	.string "Já conhece a trilha, né? Conheço um\n"
	.string "atalho até a praia. Quer ir?$"

FolcloreRota2_Text_GuiaNao:
	.string "Quando quiser, é só falar comigo.$"

FolcloreRota2_Text_Assistente:
	.string "Sou assistente da SCORZA.\p"
	.string "Para capturar, enfraqueça o Pokémon\n"
	.string "na batalha e escolha BOLA.\p"
	.string "Quanto menos HP ele tiver, mais\n"
	.string "fácil fica!$"

FolcloreRota2_Text_Menino:
	.string "Neste bosque aparecem Pokémon de\n"
	.string "inseto e de planta. De noite, até\l"
	.string "uns fantasmas!$"

FolcloreRota2_Text_Placa:
	.string "TRILHA DOS PÉS VIRADOS\n"
	.string "Fale com o guia antes de entrar.$"

FolcloreRota2_OnTransition:
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	end

@ 1ª viagem do Celebi: um brilho leva o jogador ao passado da mata.
FolcloreRota2_EventScript_Celebi::
	lockall
	clearflag FLAG_HIDE_FOLCLORE_PASSADO
	addobject LOCALID_FOLCLORE_CELEBI_R2
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox FolcloreRota2_Text_CelebiBrilho, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_FOLCLORE_CELEBI_R2
	msgbox FolcloreRota2_Text_CelebiVisao, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_FROM_WHITE
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	msgbox FolcloreRota2_Text_CelebiVolta, MSGBOX_DEFAULT
	setvar VAR_FOLCLORE_CELEBI, 1
	releaseall
	end
FolcloreRota2_Text_CelebiBrilho:
	.string "Um brilho verde passa voando\n"
	.string "entre as árvores...\p"
	.string "Uma criaturinha olha pra você\n"
	.string "e some num clarão!$"
FolcloreRota2_Text_CelebiVisao:
	.string "Por um instante, você vê a\n"
	.string "mata de outro tempo: homens\l"
	.string "derrubando árvores...\p"
	.string "...e um menino de pés virados\n"
	.string "pra trás espantando todos com\l"
	.string "um assobio. É o CURUPIRA!$"
FolcloreRota2_Text_CelebiVolta:
	.string "O brilho some. Tudo voltou ao\n"
	.string "normal.\p"
	.string "Que visão foi aquela? Melhor\n"
	.string "contar pra DRA. JACIRA\l"
	.string "depois...$"
