# AI Voice Typing

Ditado por voz com IA em qualquer app do Windows. Aperte um atalho, fale e solte: o texto
aparece no campo onde está o cursor, já com pontuação e no estilo que você escolheu.

É um único `.exe`, sem instalador e sem serviço em segundo plano além do próprio app.

## O que ele faz

- **Ditado em qualquer app:** `Ctrl+Shift+Espaço` (configurável) começa e termina a gravação.
  O texto é colado sozinho, ou só copiado, se você preferir.
- **Estilos:** Natural, Profissional, Prompt (enxuga a fala para mandar a outra IA), Cru e Só
  transcrição. Você também pode criar os seus.
- **Com IA ou sem IA, antes de enviar:** enquanto você fala, a cápsula mostra "Com IA" e "Sem IA"
  (`Tab` alterna). Sem IA, o texto não passa pela IA que reescreve.
- **Tradução:** um atalho próprio dita e já traduz.
- **Comando:** selecione um texto, aperte o atalho e diga o que fazer com ele.
- **Prévia ao vivo** enquanto você fala e **filtro de vozes ao redor** para salas barulhentas.
- **Histórico:** os ditados da sessão ficam na memória. Se você quiser guardar, a opção
  "Salvar o histórico em arquivo" (Configurações > Geral, desligada por padrão) grava um `.txt`
  por mês em `%LOCALAPPDATA%\AIVoiceTyping\historico`.
- **Modo reunião:** transcreve uma reunião do Teams, Meet, Zoom ou outro app e, no fim, pode
  gerar a ata (veja abaixo).
- **Listas importadas:** planilhas de códigos, substituições e estilos (veja abaixo).

## Provedores

O app não tem servidor próprio: ele usa a sua chave de um destes provedores.

| Provedor | Transcrição | IA de texto |
|---|---|---|
| Groq (tem plano gratuito) | sim | sim |
| Google Gemini | sim | sim |
| Mistral | sim | sim |
| OpenAI | sim | sim |
| OpenRouter | não | sim |
| Compatível com OpenAI (servidor próprio, Ollama etc.) | depende | sim |

**Privacidade:** o áudio vai para o provedor de transcrição, e o texto vai para o provedor de IA
(quando o estilo usa IA). Confira a política de dados de cada um antes de ditar informações
sensíveis. As chaves ficam no registro do Windows, criptografadas para a sua conta (DPAPI). O
texto ditado só vai para o disco se você ligar "Salvar o histórico em arquivo", e esse arquivo
não é criptografado. No modo reunião, o áudio da reunião vai para o provedor de transcrição e,
se você pedir a ata, a transcrição vai para o provedor de IA. O log técnico
(`%LOCALAPPDATA%\AIVoiceTyping\log.txt`) nunca guarda o texto ditado.

## Como usar

1. Baixe o `digitacao-por-voz-ia.exe` na página de
   [Releases](https://github.com/marcusaraujodev-art/digitacao-por-voz-ia/releases/latest)
   (ou compile, veja abaixo) e dê dois cliques. Como o `.exe` não tem assinatura digital, o
   Windows pode mostrar "O Windows protegeu o computador": clique em "Mais informações" >
   "Executar assim mesmo".
2. Na primeira vez, o app pede a chave de um provedor.
3. Clique em qualquer campo de texto, aperte `Ctrl+Shift+Espaço`, fale e aperte de novo.

As configurações abrem pelo ícone na área de notificação, ou abrindo o `.exe` de novo. Pelo
mesmo ícone, dá para escolher "Iniciar com o Windows".

## Modo reunião

Inicie pelo ícone da bandeja (**Iniciar modo reunião**) ou em **Configurações > Geral > Modo
reunião**. O app grava duas coisas: o seu microfone ("Você") e o som que sai do computador
("Participantes"). Por isso funciona com qualquer app de reunião, sem integração e sem entrar na
reunião como participante.

- **Transcrição:** sai em blocos de cerca de 30 segundos enquanto a reunião acontece, com a hora
  e quem falou, em `%LOCALAPPDATA%\AIVoiceTyping\reunioes\reuniao-AAAA-MM-DD-HHMM.txt`. Os
  trechos em silêncio não são enviados. A transcrição não gasta tokens de IA de texto.
- **Ata com IA** (resumo, pontos discutidos, decisões, tarefas e pendências): escolha entre
  "Perguntar no fim" (padrão), "Sempre gerar a ata" ou "Só a transcrição". Em reuniões longas,
  a ata é feita por partes, para caber no limite do provedor. Ela vai para um arquivo
  `...-ata.txt` ao lado da transcrição.
- **Avisar os participantes:** ligado (padrão), ao começar o app copia um aviso de que a reunião
  está sendo transcrita, para você colar no chat da reunião. Avisar os participantes é sua
  responsabilidade: em muitos lugares, gravar sem consentimento é proibido.
- **Use fone de ouvido.** Com caixa de som, o microfone também capta os participantes, e as
  falas deles aparecem duas vezes.
- O app não separa os participantes entre si: todos aparecem como "Participantes". A reunião
  para sozinha depois de 4 horas.

## Listas importadas (planilhas)

Para um vocabulário de trabalho, importe planilhas salvas como CSV em
**Configurações > Estilos > Listas importadas > Importar planilha...**. O app reconhece o tipo
pelo conteúdo:

| Tipo | Colunas | Exemplo |
|---|---|---|
| Catálogo de códigos | código;nome | `AB0123;Cadastro de clientes` |
| Substituições | o que a transcrição escreve;o que deve sair | `uatsap;WhatsApp` |
| Estilos | Estilo;Descrição;Instrução;Nome dos códigos | uma linha por estilo |

- **Códigos:** uma sigla de 2 ou 3 letras seguida de número, com 6 caracteres no total. Ao
  ditar "ab 123", "a bê 123" ou "ab cento e vinte e três", o texto sai `AB0123`, mas só quando
  o código existe no catálogo. A opção "Escrever o nome do código" deixa `AB0123 - Cadastro de
  clientes`.
- **Substituições:** valem por palavra inteira, sem diferenciar maiúsculas. Uma linha
  `XY#;AB#` faz a sigla XY seguida de número valer como AB.
- **Estilos:** a coluna "Nome dos códigos" (sim/não) faz o estilo sempre escrever o nome junto
  do código.

As listas ficam em `%LOCALAPPDATA%\AIVoiceTyping`. Também funcionam os arquivos
`programas.csv` e `substituicoes.csv` ao lado do `.exe` (numa pasta de rede da equipe, por
exemplo). Para ditar sem elas, desmarque "Usar listas importadas" no ícone da bandeja.

## Como compilar

Você precisa de:

1. **LLVM-MinGW** (compilador C++23 para Windows):
   `winget install MartinStorsjo.LLVM-MinGW.UCRT`, ou o zip `ucrt-x86_64` de
   [github.com/mstorsjo/llvm-mingw/releases](https://github.com/mstorsjo/llvm-mingw/releases).
2. **cppwinrt.exe**, do pacote NuGet
   [Microsoft.Windows.CppWinRT](https://www.nuget.org/packages/Microsoft.Windows.CppWinRT) (o
   `.nupkg` é um zip; o executável fica em `bin\cppwinrt.exe`). Ele só é usado na primeira
   compilação.

Depois, no Prompt de Comando:

```bat
set LLVM_MINGW=C:\caminho\llvm-mingw-ucrt-x86_64
set CPPWINRT=C:\caminho\cppwinrt.exe
build.bat
```

O código fica em `src\`: `app.cpp` inclui as partes em ordem, e o índice delas está no topo
desse arquivo.

## Licença e créditos

Licença MIT (veja [LICENSE](LICENSE)). Baseado no mod "AI Voice Typing" para Windhawk, de
caliberda (Júlio Caliberda), também sob a licença MIT: o aviso original está em
[LICENCA-TERCEIROS.txt](LICENCA-TERCEIROS.txt).
