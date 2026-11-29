@ Pokémon: Folclore — Lagoa Escura (área opcional): Darkrai e Cresselia nas noites de sexta, depois da Liga.

FolcloreLagoaEscura_MapScripts::
	.byte 0

FolcloreLagoaEscura_EventScript_Placa::
	msgbox FolcloreLagoaEscura_Text_Placa, MSGBOX_SIGN
	end

FolcloreLagoaEscura_Text_Placa:
	.string "LAGOA ESCURA\p"
	.string "Leste: ROTA 9$"

FolcloreLagoaEscura_EventScript_Contador::
	msgbox FolcloreLagoaEscura_Text_Contador, MSGBOX_NPC
	end

FolcloreLagoaEscura_Text_Contador:
	.string "Senta que eu conto do\n"
	.string "LOBISOMEM. Na sexta de lua\l"
	.string "cheia, o sétimo filho vira\l"
	.string "bicho...\p"
	.string "E nessas noites a lagoa fica\n"
	.string "preta como piche. Tem quem\l"
	.string "veja um pesadelo andando sobre\l"
	.string "a água.$"

FolcloreLagoaEscura_EventScript_Bruxa::
	trainerbattle_single TRAINER_CHARLIE, FolcloreLagoaEscura_Text_BruxaIntro, FolcloreLagoaEscura_Text_BruxaDerrota
	msgbox FolcloreLagoaEscura_Text_BruxaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreLagoaEscura_Text_BruxaIntro:
	.string "Hi hi hi! A lagoa é minha!$"

FolcloreLagoaEscura_Text_BruxaDerrota:
	.string "Minha poção desandou!$"

FolcloreLagoaEscura_Text_BruxaDepois:
	.string "Volte numa sexta à noite... se\n"
	.string "tiver coragem.$"
