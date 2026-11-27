# Prática 04 — guia de estudo, montagem e apresentação

## 1. Objetivo e estado do trabalho

A prática usa interrupções externas no STM32F103C8T6. Um programa executa uma sequência de quatro LEDs e responde a três botões do shield. Os itens do enunciado estão todos na mesma aplicação:

| Item | O que se deve observar | Controle |
|---|---|---|
| B.1 | LEDs percorrem D1, D2, D3 e D4; os tempos rodam entre eles | A1 / PA1 |
| B.2 | Uma apertada resulta em uma ação, apesar do bouncing normal | A1, A2 e A3 |
| B.3 | A ordem dos LEDs inverte a cada acionamento | A2 / PA2 |
| B.4 | Sequência pausa, os quatro LEDs piscam juntos seis vezes e a sequência continua | A3 / PA3 |

O projeto foi preparado a partir do `Pratica_04` recebido, mas **a compilação para ARM e a execução na placa ainda não foram verificadas**. Os passos de teste abaixo especificam resultados esperados, não medições realizadas. Não basta abrir a IDE: ainda será preciso compilar, gravar e conferir em bancada antes da apresentação.

## 2. Materiais e ligações

- Placa da disciplina com **STM32F103C8T6**, HSE de 8 MHz, e shield multifunção descrito no enunciado.
- Programador ST-LINK compatível e cabos apropriados; computador com Windows e STM32CubeIDE.
- A alimentação, a pinagem e a tensão de referência do ST-LINK devem seguir o esquema da placa da disciplina; confira antes de conectar. Normalmente a ligação SWD precisa de SWDIO, SWCLK, GND e referência de tensão; não presuma que todo ST-LINK alimenta a placa. Não conecte 5 V a um pino de 3,3 V.

| Componente | Pino | Funcionamento previsto |
|---|---|---|
| Botão A1 | PA1 / EXTI1 | Em repouso, alto pelo pull-up externo; ao apertar, borda de descida |
| Botão A2 | PA2 / EXTI2 | Mesmo princípio |
| Botão A3 | PA3 / EXTI3 | Mesmo princípio |
| LED D1 | PB15 | Ativo em nível baixo |
| LED D2 | PB14 | Ativo em nível baixo |
| LED D3 | PB13 | Ativo em nível baixo |
| LED D4 | PB12 | Ativo em nível baixo |

O projeto usa `GPIO_NOPULL` nas entradas porque o enunciado informa resistores de pull-up externos no shield. Uma montagem diferente, sem esses resistores, exige a polarização adequada; pino flutuante pode gerar eventos falsos. A identificação D1–D4 segue o exemplo do material; confirme no shield físico.

## 3. Instalar e abrir a IDE

1. Baixe e instale o [STM32CubeIDE da ST](https://www.st.com/content/st_com/en/stm32cubeide.html?tab=installer), seguindo o instalador. Um cadastro ST pode ser solicitado. O projeto inclui os arquivos de biblioteca usados, mas a IDE precisa ter o compilador GNU para STM32 e os componentes de debug instalados.
2. Para visualizar ou alterar a configuração `.ioc`, instale também o [STM32CubeMX](https://www.st.com/content/st_com/en/stm32cubemx.html). Nas versões CubeIDE 2.x ele é um programa separado; versões antigas podem apresentar integração diferente. Para apenas importar e compilar este projeto completo, não é necessário regenerá-lo no CubeMX.
3. Instale os drivers ST-LINK apropriados caso o Windows não reconheça o dispositivo. A [documentação da ST](https://dev.st.com/stm32cube-docs/prog/2.23.0/en/docs/markup/CubeProg_How_To_Start/CubeProg_Installation.html) descreve o driver fornecido com o STM32CubeProgrammer; a instalação deste programa é opcional para o fluxo de debug da IDE.
4. Abra o CubeIDE e escolha um workspace local. Importe a pasta `Laboratorio_Pratica_04/Pratica_04` pela opção de importação de projeto STM32CubeIDE; dependendo da versão, use **File > Import > General > Existing Projects into Workspace** ou **File > Import STM32 Project > STM32CubeMX/STM32CubeIDE**. Aponte para a pasta que contém `.project`, `.cproject` e `Pratica_04.ioc`. Veja a [documentação de importação da ST](https://dev.st.com/stm32cube-docs/stm32cubeide/2.3.0/en/docs/markup/QuickStart_Guide/QuickStart_Workspace.html).
5. Se o workspace já contiver outro projeto chamado `Pratica_04`, use outro workspace; o projeto recebido contém referências a esse nome. Não substitua o projeto anterior. Se a opção **Copy projects into workspace** estiver selecionada, edições posteriores serão na cópia.
6. No Project Explorer selecione `Pratica_04`, use **Project > Build Project** e procure `0 errors` no Console/Problems. O artefato esperado no perfil Debug é `Debug/Pratica_04.elf`. Se a IDE pedir migração de projeto, faça uma cópia de segurança e aceite quando for apropriado à versão instalada.
7. Conecte a placa e ST-LINK conforme o hardware. Selecione **Run > Debug As > STM32 Cortex-M C/C++ Application** (o nome pode variar), escolha ST-LINK/SWD se solicitado. Na primeira vez, a IDE configura o debug e grava o ELF. Se parar em `main`, pressione **Resume**. O reset da placa reinicia a demonstração. Usar **Run** em configuração equivalente também é possível.

### Caso precise conferir o `.ioc`

No CubeMX, confira `STM32F103C8T6`, SYS como Serial Wire, HSE de 8 MHz, PLL ×9 e HCLK 72 MHz; PA1, PA2 e PA3 como GPIO_EXTI1/2/3 com **falling edge**; linhas EXTI1/2/3 habilitadas no NVIC; PB12–PB15 como saída push-pull inicialmente em nível alto. `Pratica_04.ioc` foi atualizado para PA3. As rotinas e a inicialização foram ajustadas no projeto; **não há necessidade de gerar código para começar**. Se regenerar, faça backup e verifique novamente GPIO, NVIC, `EXTI1/2/3_IRQHandler`, a chamada HAL e os arquivos `lab04.c` e `lab04.h`; a regeneração depende da versão e não foi testada aqui.

### Quando algo não funcionar

- **Build falha:** abra os primeiros erros no Console; verifique se importou a pasta correta, se `Core/Src/lab04.c` está no projeto, se `Drivers` existe e se o toolchain da IDE está instalado. Não confunda build de PC com compilação para o ARM.
- **ST-LINK não conecta:** confirme driver, alimentação, GND, SWDIO, SWCLK, referência de tensão e placa selecionada. Experimente reset e conexão *under reset* se disponível; siga o esquema da sua placa.
- **Nenhum LED pisca:** veja se a execução saiu do breakpoint em `main`, se o HSE realmente é de 8 MHz e se o shield/polaridade correspondem ao material. Se o HSE falhar, `Error_Handler` pode parar a aplicação.
- **Botões respondem de forma inesperada:** confira pull-ups e pinos, linhas EXTI/NVIC, borda de descida e mapeamento físico dos botões. Verifique se não está mantendo o botão pressionado e conte apenas apertadas separadas por pelo menos 200 ms.

## 4. O que o firmware faz

### Visão geral

1. `HAL_Init()` inicia a HAL e o tick; `SystemClock_Config()` configura o clock. A GPIO configura saídas e as entradas de interrupção; o NVIC habilita as três IRQs.
2. A máquina inicia com D1 aceso, modo 0 e sentido crescente. O laço principal lê o tempo em `HAL_GetTick()` e chama `lab04_buttons`, `lab04_update` e `write_leds`.
3. Uma borda de descida provoca a IRQ correspondente. `EXTI1/2/3_IRQHandler` chama `HAL_GPIO_EXTI_IRQHandler`, que limpa a pendência EXTI e chama `HAL_GPIO_EXTI_Callback`.
4. O callback identifica o botão, verifica o debounce e registra um bit em `pending_buttons`. Não espera, não pisca LEDs e não usa `HAL_Delay` na interrupção. As três interrupções estão com a mesma prioridade, portanto não se interrompem entre si.
5. `take_buttons` desabilita interrupções por um intervalo curto, copia e limpa os bits e restaura o estado anterior via PRIMASK. Isso evita perder uma atualização entre ler e limpar. O laço aplica os eventos e atualiza os LEDs.

`volatile` em `pending_buttons` informa ao compilador que o valor pode mudar fora do fluxo normal; **não substitui** proteção para operações compostas. A máscara registra se houve pelo menos um evento de cada botão, não é uma fila: eventos repetidos do mesmo botão antes da próxima leitura podem ser agrupados. Com debounce de 200 ms e laço livre isso não deve ocorrer no uso normal.

### B.1 — sequência e rodízio

`Lab04` guarda `led` (0 a 3, representando D1 a D4), `on`, `phase_start`, `mode` e `reverse`. `lab04_init` começa em D1 ligado. Em `lab04_update`, quando `now - phase_start` atinge o tempo da fase, um LED aceso apaga; após outra fase com o mesmo tempo, passa ao próximo LED e o acende. Assim, o programa mantém no máximo um LED aceso na sequência normal e não bloqueia o processador durante a espera.

`lab04_duration` usa a tabela `{600, 240, 120, 60}` e o índice `(led + mode) % 4`. O botão A1 incrementa `mode` módulo 4. Os números são milissegundos **por fase ligada e por fase desligada**, como o exemplo do material; cada ciclo de um LED no seu turno soma as duas fases.

| Modo | D1 ON/OFF (ms) | D2 ON/OFF (ms) | D3 ON/OFF (ms) | D4 ON/OFF (ms) |
|---|---:|---:|---:|---:|
| 0 | 600 / 600 | 240 / 240 | 120 / 120 | 60 / 60 |
| 1 | 240 / 240 | 120 / 120 | 60 / 60 | 600 / 600 |
| 2 | 120 / 120 | 60 / 60 | 600 / 600 | 240 / 240 |
| 3 | 60 / 60 | 600 / 600 | 240 / 240 | 120 / 120 |

No modo 0, D1 é o mais lento; no modo 1, o tempo de 600 ms passa a D4 e D1 recebe 240 ms. Ao mudar de modo, o tempo é recalculado imediatamente para a fase atual; se o novo limite já tiver sido atingido, ela termina no próximo laço. O texto introdutório usa a expressão “o LED piscando mais lento se torna o mais rápido”, mas a tabela e o `switch` do exemplo fornecido mostram este rodízio; esta implementação segue a tabela executável do exemplo.

`write_leds` traduz bits lógicos para PB15...PB12. Como os LEDs são ativos em nível baixo, escreve `GPIO_PIN_RESET` para ligá-los e `GPIO_PIN_SET` para apagá-los. Só atualiza GPIO quando a máscara muda.

### B.2 — debounce

Um contato mecânico pode gerar várias transições rápidas antes de estabilizar. `lab04_debounce` mantém `last[3]` e `seen[3]`, um conjunto para cada botão. A primeira borda é aceita, inclusive perto da inicialização. Depois disso, outras bordas do mesmo botão antes de completar 200 ms desde a última **borda aceita** são rejeitadas. Uma borda a partir de 200 ms é aceita e atualiza o instante; botões diferentes não se bloqueiam mutuamente.

Não se espera 200 ms dentro da ISR: compara-se o timestamp e retorna-se rapidamente. É um bloqueio temporal após a primeira borda, não uma confirmação de que o contato ficou estável. Uma segunda apertada real do mesmo botão em menos de 200 ms também é rejeitada; se um contato produzir novas bordas mais de 200 ms depois, elas podem ser aceitas. O projeto original anexado declarava `tLast=0` como variável local dentro da ISR, de modo que a informação se perdia em cada chamada. Aqui os tempos persistem.

### B.3 — sentido

Cada A2 aceito alterna `reverse` entre 0 e 1. A inversão é aplicada **na próxima troca de LED**, após a fase atual ligada e a fase atual apagada. Com sentido normal, D1→D2→D3→D4→D1; com sentido inverso, D1→D4→D3→D2→D1. O LED não salta de posição no instante da apertada. Debounce de A2 é independente de A1.

### B.4 — seis piscadas e retorno

Ao aceitar A3, o programa guarda `pause_start`, mantém o LED e a fase normal, e entra em `flashing`. `flash_phase` começa em 0: fase par acende os quatro, fase ímpar apaga os quatro. Após 12 fases alternadas há seis acendimentos e seis apagamentos; depois o modo normal volta com o tempo restante da fase anterior. A compensação `phase_start += now - pause_start` desconta a duração da animação do relógio da sequência normal.

O enunciado chama o valor de 80 ms de “período”, expressão que pode significar ciclo completo. Aqui seguimos a convenção do exemplo de B.1: **80 ms ligado + 80 ms apagado por piscada**, com duração nominal total de 960 ms. Se o professor exigir 80 ms por ciclo completo, altere `LAB04_FLASH_PHASE_MS` de `80u` para `40u` em `lab04.h`, recompile e informe a interpretação usada. Não afirme as duas interpretações como equivalentes.

Enquanto a animação ocorre, A1 e A2 continuam aceitos e alteram modo/sentido para a sequência normal; outro A3 é ignorado, sem enfileirar nova animação. O estado e o instante pausados são conservados, embora mudar o modo também mude o limite de tempo da fase. O laço avança no máximo uma fase a cada passagem: um atraso excessivo pode alongar a animação, mas não ocultar piscadas ao pular fases.

## 5. Roteiro de testes para mostrar ao professor

Prepare a bancada e faça o build e o debug da seção 3 **antes** da apresentação. Os tempos de 60 e 80 ms são rápidos; para contagem exata grave vídeo em câmera lenta ou use analisador lógico/osciloscópio. Olho humano pode não distinguir todas as transições. Registre os resultados observados numa folha; não substitua medidas por valores esperados.

### Teste 0 — partida

1. Aperte reset e solte. Se a IDE estiver em debug, confirme que está em **Resume**.
2. Observe a sequência D1→D2→D3→D4→D1. D1 deve permanecer mais tempo aceso e apagado; D4, menos tempo.
3. Resultado nominal do modo 0: D1 600/600 ms; D2 240/240; D3 120/120; D4 60/60. Com instrumento, meça os intervalos de nível baixo e alto no pino de cada LED enquanto aquele LED está no seu turno. O intervalo entre dois turnos de D1 também inclui os turnos dos outros LEDs.

### Teste 1 — B.1, rodízio com A1

1. Após reset, aperte e solte A1 uma vez; aguarde uma volta completa.
2. Verifique modo 1: D1=240/240, D2=120/120, D3=60/60 e D4=600/600 ms. A ordem continua crescente.
3. Repita mais três vezes, espaçando as apertadas, e confronte cada modo com a tabela da seção 4. Na quarta apertada retorna ao modo 0.
4. Explique que o valor escolhido para cada LED vem do índice `(led + mode) % 4`; 600 ms muda de D1 para D4, depois D3 e D2.

### Teste 2 — B.2, debounce

1. Dê reset. Aperte e solte A1 uma vez, sem tentar outras ações, e verifique que houve apenas uma mudança da tabela.
2. Repita com A2 e veja que só ocorre uma inversão. Uma apertada em cada botão não impede a resposta do outro.
3. Para provar o limite precisamente, injete no pino uma sequência elétrica de bordas com intervalos conhecidos ou use breakpoint/teste automatizado: bordas do mesmo botão em 0, 10 e 199 ms devem produzir uma ação; outra em 200 ms desde a primeira é aceita. Um botão diferente durante a janela deve ser aceito. Apertos manuais não medem com precisão milissegundos e não provam ausência de todo bouncing.
4. Explique que apertos independentes do mesmo botão muito próximos também são filtrados por escolha de projeto.

### Teste 3 — B.3, inversão com A2

1. Dê reset, observe o sentido normal e aperte A2 uma vez.
2. Após o LED atual terminar sua fase ligada e sua fase apagada, verifique que o próximo é seu antecessor: por exemplo, depois de D2 vem D1; depois D4. Dependendo do instante da pressão, a primeira mudança pode ocorrer logo ou após a fase restante.
3. Aperte A2 novamente, espere a próxima mudança e observe o retorno ao sentido normal. Teste também depois de mudar o modo com A1: sentido e rodízio devem ser independentes.

### Teste 4 — B.4, A3 e retomada

1. Dê reset. Aperte A3 durante uma fase ligada: os quatro LEDs devem acender e apagar juntos seis vezes. Use câmera lenta ou instrumento para contar os pulsos.
2. Terminada a sexta fase apagada, o LED anterior volta aceso e termina seu tempo restante. Repita apertando A3 quando todos estão apagados na sequência normal: ao retornar, continua na fase apagada e então avança.
3. Repita com o sentido inverso ativo; a sequência deve continuar no sentido inverso. Teste A1/A2 durante as piscadas: o novo modo/sentido será usado pela sequência após o retorno. Outro A3 durante a animação não deve reiniciá-la.
4. Com instrumento, para a convenção implementada, espere cerca de 80 ms baixo e 80 ms alto em cada pulso simultâneo; seis ciclos somam cerca de 960 ms. A resolução do tick é de 1 ms e atrasos do laço podem alongar as fases.

## 6. Como apresentar e responder perguntas

**Fala sugerida:** “Começo com uma máquina de estados não bloqueante. SysTick fornece o tempo; a CPU detecta a borda de cada botão pelo EXTI e o NVIC encaminha a interrupção. O callback aplica debounce e registra um evento. O superloop consome os eventos e atualiza os LEDs. A1 gira os tempos, A2 escolhe o sentido e A3 interrompe temporariamente a sequência para seis piscadas simultâneas.”

- **Por que borda de descida?** Porque o pull-up mantém a entrada em 1 e o botão a conecta ao terra; ao apertar, há uma transição 1→0.
- **Qual a função do NVIC?** Habilitar, priorizar e encaminhar pedidos de interrupção à CPU. A linha EXTI detecta a transição configurada; o handler atende o pedido.
- **O que é uma máquina de estados?** Uma forma de representar a situação atual e decidir a próxima transição a partir de eventos e tempo. Aqui `led` e `on` representam a sequência normal; `flashing` e `flash_phase` a animação de A3.
- **Por que não usar `HAL_Delay` na ISR?** Uma ISR longa impede ou atrasa outras interrupções e pode bloquear o tick necessário ao próprio `HAL_Delay`. Marcar o evento e sair preserva a capacidade de resposta.
- **Polling resolveria?** Sim, lendo os botões repetidamente no laço e aplicando debounce, mas consome verificações contínuas e pode perder eventos curtos se o laço ficar ocupado. Interrupção sinaliza a borda mesmo enquanto o código principal executa outras tarefas, sujeita à configuração e aos tempos de atendimento.
- **Por que não comparar `now >= inicio + intervalo`?** A subtração sem sinal `(uint32_t)(now - inicio)` funciona também na volta do contador de 32 bits, para intervalos curtos como os desta prática.
- **Poderia usar uma variável global em vez de `get_modo_oper()`?** Sim, com declaração apropriada, `volatile` quando compartilhada com ISR e proteção para operações compostas. O getter encapsula acesso; nesta solução a ISR registra eventos e só o laço altera a estrutura `Lab04`, evitando compartilhá-la diretamente.
- **Qual a diferença entre período e duração da fase?** Período é um ciclo completo; aqui `600 ms` representa 600 ms ligado e 600 ms desligado no turno de D1, portanto 1.200 ms nessas duas fases. Para A3 foi documentada explicitamente a interpretação escolhida.
- **O que não foi verificado?** O build para o microcontrolador e o comportamento elétrico na placa precisam ser realizados; diga ao professor os resultados realmente observados após esses testes.

## 7. Testes da lógica no computador

Em um terminal com GCC nativo de PC funcional, a partir da pasta `Laboratorio_Pratica_04`:

```powershell
gcc -std=c11 -Wall -Wextra -Werror -I Pratica_04/Core/Inc testes/test_lab04.c Pratica_04/Core/Src/lab04.c -o testes/test_lab04.exe
.\testes\test_lab04.exe
```

O teste cobre valores dos quatro modos, limites e independência do debounce, sequência e inversão, seis pulsos, pausa/retorno e volta do contador. Foi compilado e executado com sucesso usando Clang 14; os arquivos principais também passaram por verificação de sintaxe configurada para Cortex-M3 com os cabeçalhos HAL. Ainda não foi feito um build completo para o alvo. Esses testes não substituem a compilação e vinculação ARM, a configuração CubeMX, os drivers, nem a verificação do hardware.
