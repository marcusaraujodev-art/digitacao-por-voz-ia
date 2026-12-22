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
não é criptografado. O log técnico (`%LOCALAPPDATA%\AIVoiceTyping\log.txt`) nunca guarda o
texto ditado.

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
