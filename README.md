# Simulador de Transmissão de Dados — TR1

Simulador de transmissão e recepção de dados desenvolvido em **C++17**, com interface gráfica em **GTK 3**, para a disciplina de **Teleinformática e Redes 1 (TR1)** da Universidade de Brasília (UnB).

O projeto simula a comunicação entre um transmissor e um receptor, passando pelas camadas de aplicação, enlace e física. O transmissor e o receptor rodam em **threads separadas** e se comunicam apenas por um **meio de comunicação** que soma ruído gaussiano ao sinal elétrico, como na Figura 1 do enunciado.

A interface segue a Figura 1: um bloco de **configuração geral** e duas colunas, **Tx** e **Rx**, com as saídas de cada camada (texto, bits e amostradores de sinal).

## 1. Objetivo

O objetivo do projeto é implementar, de forma prática, os conceitos de transmissão digital de dados estudados em Teleinformática e Redes 1.

O simulador permite observar como uma mensagem textual é convertida em bits, dividida em quadros pela camada de enlace, transformada em um sinal pela camada física, transmitida por um canal sujeito a ruído e reconstruída pelo receptor.

Também permite analisar situações em que o ruído modifica os bits recebidos, verificando a atuação dos mecanismos de detecção e correção de erros em cada quadro.

O projeto foi desenvolvido com implementações próprias dos algoritmos de comunicação, sem utilizar bibliotecas externas para realizar as operações de CRC, checksum, Hamming, enquadramento ou modulação.

## 2. Funcionalidades

* Conversão de mensagens de texto em sequências de bits e reconstrução do texto recebido.
* Transmissor e receptor em threads separadas, ligados por um meio de comunicação com ruído AWGN.
* Divisão da mensagem em quadros, com **tamanho máximo de quadro** configurável (1 a 250 bytes de dados).
* Quatro técnicas de enquadramento: contagem de caracteres, flags com inserção de bytes, flags com inserção de bits e entrelaçamento de bits.
* Detecção de erros por bit de paridade par, checksum (com **tamanho do EDC** de 8, 16 ou 32 bits) e CRC-32, além da paridade por colunas (extra).
* Correção de erros pelo código de Hamming, em cada quadro.
* Três modulações digitais (NRZ-Polar, Manchester e Bipolar) e quatro modulações analógicas (ASK, FSK, 8PSK e 32-QAM).
* Ruído com média e desvio-padrão configuráveis.
* Saídas de cada camada no transmissor e no receptor, inclusive o resultado da verificação de cada quadro (aceito, corrigido ou descartado).

## 3. Tecnologias utilizadas

| Tecnologia   | Finalidade                                  |
| ------------ | ------------------------------------------- |
| C++17        | Implementação do simulador e dos protocolos |
| GTK 3        | Interface gráfica                           |
| std::thread  | Threads do transmissor e do receptor        |
| CMake        | Configuração e compilação                   |
| GCC/G++      | Compilação do código C++                    |
| Linux        | Ambiente de desenvolvimento e execução      |
| Git e GitHub | Versionamento do projeto                    |

A biblioteca padrão do C++ é utilizada para estruturas de dados, operações matemáticas, threads, geração de números aleatórios e tratamento de exceções.

## 4. Arquitetura do simulador

O projeto foi organizado em módulos, um para cada bloco da Figura 1.

```text
          Thread TX                                   Thread RX
 Aplicação: texto -> bits                    Aplicação: bits -> texto
 Enlace: dados -> EDC -> enquadramento       Enlace: desenquadramento -> verificação/correção
 Física: codificador -> (NRZ) -> modulador   Física: demodulador -> (NRZ) -> decodificador
                 |                                              ^
                 +------> Meio de comunicação (V + AWGN) -------+
```

### Configuração geral (`Configuracao.hpp`)

Reúne os protocolos e parâmetros escolhidos na interface: tamanho máximo de quadro, tamanho do EDC, tipos de enquadramento, de detecção/correção e de modulação digital e analógica, e o ruído. A mesma configuração é conhecida pelo transmissor e pelo receptor, como em um enlace real em que os dois lados combinam os protocolos antes de se comunicar.

### Camada de aplicação (`Aplicacao`)

Converte o texto em bits (8 bits por byte, do mais significativo para o menos significativo) e os bits recebidos de volta em texto.

### Camada de enlace (`CamadaEnlace`)

No transmissor, divide os bits da aplicação em quadros de até "tamanho máximo de quadro" bytes. Em cada quadro, acrescenta o EDC e depois aplica o enquadramento. Os quadros são concatenados num fluxo único para a camada física.

No receptor, separa os quadros do fluxo, retira o enquadramento, verifica ou corrige o EDC e entrega à aplicação apenas os dados dos quadros aceitos. Quadros com erro detectado são descartados e sinalizados na interface.

### Camada física (`CamadaFisica`)

Converte o fluxo de quadros em sinal elétrico (tensão, em volts) e faz o caminho inverso no receptor. Implementa a modulação digital (banda-base) e a modulação por portadora.

### Meio de comunicação (`MeioComunicacao`)

Liga a thread TX à thread RX. O transmissor coloca o sinal no meio, que soma a cada amostra um ruído gaussiano n(x, σ); o receptor retira o sinal do meio. O acesso é protegido por `std::mutex` e `std::condition_variable`.

### Simulador (`Simulador`)

Contém a rotina principal (`main`) e as rotinas que chamam as camadas: `executarTransmissor` (thread TX), `executarReceptor` (thread RX) e `simularComunicacao`, que cria o meio e as duas threads. O receptor só recebe o sinal que saiu do meio e a configuração geral; nenhuma informação do transmissor é passada a ele diretamente.

### Interface gráfica (`InterfaceGUI`)

Permite configurar a simulação, digitar a mensagem e ver as saídas de cada camada do transmissor e do receptor.

## 5. Modulação digital e modulação por portadora

### 5.1. Modulação digital (banda-base)

| Técnica   | Bit 1                      | Bit 0              | Amostras por bit | Decisão no receptor                     |
| --------- | -------------------------- | ------------------ | ---------------- | --------------------------------------- |
| NRZ-Polar | +1 V                       | -1 V               | 1                | tensão > 0 V é bit 1                     |
| Manchester| +1 V e depois -1 V         | -1 V e depois +1 V | 2                | compara as duas metades do bit          |
| Bipolar   | alterna entre +1 V e -1 V  | 0 V                | 1                | \|tensão\| ≥ 0,5 V é bit 1               |

### 5.2. Modulação por portadora

Como na Figura 1, o codificador banda-base entrega o sinal **NRZ-Polar** ao modulador, e o demodulador devolve o sinal NRZ-Polar recuperado ao decodificador. Por isso, quando uma modulação analógica é escolhida, o menu de modulação digital fica desabilitado: Manchester e Bipolar são usados na transmissão em banda-base (modulação analógica "Nenhuma").

Cada bit (ASK, FSK) ou símbolo (8PSK, 32-QAM) usa 20 amostras, correspondentes a um período da portadora. A demodulação é coerente, por correlação com as portadoras de referência.

* **ASK:** bit 1 é a portadora com 1 V de amplitude; bit 0 é a ausência de portadora. O receptor estima a amplitude e compara com 0,5 V.
* **FSK:** bit 0 usa 1 ciclo da portadora por bit, e bit 1 usa 2 ciclos. O receptor escolhe a frequência de maior correlação.
* **8PSK:** agrupa 3 bits por símbolo, em 8 fases com código Gray (fases vizinhas diferem em 1 bit) e amplitude constante de 1 V.
* **32-QAM:** agrupa 5 bits por símbolo. Usa a constelação em cruz: as componentes I e Q assumem os níveis {-5, -3, -1, 1, 3, 5} × 0,2 V, numa grade 6 × 6 sem os 4 cantos (32 pontos, distância mínima de 0,4 V). O receptor escolhe o ponto mais próximo.

No 8PSK e no 32-QAM, o transmissor acrescenta bits 0 ao final do fluxo para completar o último símbolo. Eles ficam depois do último quadro, e a camada de enlace do receptor os ignora.

## 6. Técnicas de enquadramento

O enquadramento é aplicado ao conteúdo de cada quadro (dados + EDC). Como o fluxo tem vários quadros em sequência, o receptor precisa encontrar onde cada um começa e termina.

### 6.1. Contagem de caracteres

Um byte inicial informa o tamanho total do quadro em bytes (cabeçalho + conteúdo). O receptor lê a contagem, separa o quadro e passa para o próximo. Se a contagem for corrompida pelo ruído, o receptor perde o sincronismo e descarta o restante do fluxo, que é a limitação clássica desse método. O limite de 250 bytes de dados por quadro garante que qualquer quadro caiba na contagem de 1 byte.

### 6.2. Flags com inserção de bytes

Cada quadro começa e termina com `FLAG = 0x0F`. Se `FLAG` ou `ESC = 0x1B` aparecerem no conteúdo, o transmissor insere um `ESC` antes deles. O receptor separa os quadros pelas flags; se uma flag for corrompida, os quadros afetados são descartados e o receptor se ressincroniza na próxima flag.

### 6.3. Flags com inserção de bits

Cada quadro é delimitado pela sequência `01111110`. Após cinco bits `1` consecutivos no conteúdo, o transmissor insere um bit `0`. O receptor procura as flags no fluxo, remove os bits inseridos e também se ressincroniza na próxima flag em caso de erro.

### 6.4. Entrelaçamento de bits

O conteúdo do quadro é escrito numa matriz de oito colunas (um byte por linha) e transmitido coluna por coluna, o que espalha erros em rajada por bytes diferentes. Como o entrelaçamento não usa delimitadores, todos os quadros têm o tamanho de um quadro cheio, definido pela configuração geral; o último vai até o fim do fluxo. Um erro nunca faz o receptor perder o sincronismo.

## 7. Detecção e correção de erros

O EDC é calculado sobre os dados de cada quadro e fica dentro do quadro, antes do enquadramento (ordem da Figura 1). O conteúdo (dados + EDC) é completado até um número inteiro de bytes, exigido pela contagem, pela inserção de bytes e pelo entrelaçamento.

| Método                | EDC por quadro                                      | No receptor                                   |
| --------------------- | --------------------------------------------------- | --------------------------------------------- |
| Bit de paridade par   | 1 bit (mais 7 zeros para fechar o byte)             | detecta número ímpar de bits errados          |
| Checksum              | 8, 16 ou 32 bits ("Tamanho do EDC")                 | recalcula e compara                           |
| CRC-32 (IEEE 802)     | 32 bits                                             | recalcula e compara                           |
| Código de Hamming     | r bits de paridade, com 2^r ≥ m + r + 1             | corrige 1 bit por quadro                      |
| Paridade por colunas  | 8 bits (extra, não pedido no enunciado)             | detecta erro em uma das 8 colunas             |

### 7.1. Paridade par

Conta os bits `1` dos dados e acrescenta um bit para que o total seja par.

### 7.2. Checksum

Divide os dados em palavras do tamanho do EDC (8, 16 ou 32 bits), soma-as em complemento de um com o "vai um" circular e acrescenta o complemento da soma. A última palavra é completada com zeros, como no checksum da Internet (com 16 bits, o resultado coincide com o exemplo da RFC 1071).

### 7.3. CRC-32

Usa o gerador do padrão IEEE 802 (0x04C11DB7, implementado na forma refletida 0xEDB88320), com valor inicial e XOR final 0xFFFFFFFF. CRC-32("123456789") = 0xCBF43926.

### 7.4. Código de Hamming

O código é aplicado a cada quadro. Para `m` bits de dados, usa o menor `r` com 2^r ≥ m + r + 1, e os bits de paridade ficam nas posições potência de 2 (1, 2, 4, 8, ...). Exemplos: 16 bits de dados geram 21 bits; 64 bits (8 bytes) geram 71 bits.

O receptor calcula a síndrome. Se ela for diferente de zero, aponta a posição do bit errado, que é invertido; a interface mostra qual bit foi corrigido. Como a correção vale para 1 erro por quadro, quadros menores toleram mais erros na mensagem inteira. Com dois ou mais erros no mesmo quadro, o código pode corrigir a posição errada sem perceber.

### 7.5. Paridade por colunas (extra)

Calcula, por XOR, um bit de paridade para cada uma das oito posições de bit dos bytes do quadro.

## 8. Meio de comunicação e ruído AWGN

O sinal é transportado como valores de tensão (V). O meio soma a cada amostra um valor sorteado de uma distribuição normal n(x, σ), com média `x` e desvio-padrão `σ` configuráveis. Com σ = 0, o ruído vale exatamente a média (um deslocamento constante); com x = 0 e σ = 0, o canal não altera o sinal.

## 9. Fluxo de transmissão e recepção

**Thread TX**

1. Converte a mensagem digitada em bits.
2. Divide os bits em quadros de até "tamanho máximo de quadro" bytes.
3. Acrescenta o EDC a cada quadro e aplica o enquadramento.
4. Codifica o fluxo de quadros em banda-base e, se houver modulação analógica, modula a portadora a partir do NRZ.
5. Envia o sinal ao meio de comunicação.

**Meio de comunicação**

Soma o ruído AWGN ao sinal e o entrega ao receptor.

**Thread RX**

1. Retira o sinal do meio.
2. Demodula (se houver portadora) e decodifica o sinal em bits.
3. Separa os quadros do fluxo e retira o enquadramento.
4. Verifica ou corrige o EDC de cada quadro e descarta os quadros com erro detectado.
5. Converte os dados dos quadros aceitos em texto.

## 10. Interface gráfica

A janela segue a Figura 1 do enunciado:

* **Configuração geral:** tamanho máximo de quadro, tamanho do EDC (usado pelo checksum), tipo de enquadramento, tipo de detecção ou correção, tipo de modulação digital, tipo de modulação analógica e ruído (média x e desvio-padrão σ). Os campos de ruído aceitam vírgula ou ponto como separador decimal (`0,5` ou `0.5`).
* **Entrada de texto** do transmissor e botão **Transmitir** (ou tecla Enter).
* **Coluna Tx e coluna Rx**, com:
  * Aplicação: saída de texto e saída de bits.
  * Enlace: saída de bits da detecção/correção (dados e EDC de cada quadro; no receptor, se o quadro foi aceito, corrigido ou descartado) e saída de bits do enquadramento/desenquadramento.
  * Física: amostradores de sinal do codificador/decodificador banda-base e do modulador/demodulador. Os gráficos indicam a escala em volts e podem ser rolados na horizontal para ver o sinal inteiro. Sinais banda-base são desenhados em degraus.
* Uma linha de resultado indica se a mensagem chegou correta, incompleta (quadros descartados ou perda de sincronismo) ou com erros não detectados.

Se o ruído gerar caracteres de controle ou bytes que não formam texto válido, eles aparecem como `�` na mensagem recebida.

## 11. Estrutura do projeto

```text
Trabalho-Teleinformatica-e-Redes-1/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── Aplicacao.hpp
│   ├── CamadaEnlace.hpp
│   ├── CamadaFisica.hpp
│   ├── Configuracao.hpp
│   ├── InterfaceGUI.hpp
│   ├── MeioComunicacao.hpp
│   └── Simulador.hpp
└── src/
    ├── Aplicacao.cpp
    ├── CamadaEnlace.cpp
    ├── CamadaFisica.cpp
    ├── InterfaceGUI.cpp
    ├── MeioComunicacao.cpp
    └── Simulador.cpp
```

Os arquivos `.hpp` contêm as declarações das funções e estruturas utilizadas no projeto. Os arquivos `.cpp` contêm suas implementações. O arquivo `Simulador.cpp` contém a rotina principal e as rotinas das threads do transmissor e do receptor.

## 12. Requisitos para execução

O projeto foi desenvolvido para Linux e utiliza as seguintes dependências:

* Compilador compatível com C++17.
* CMake 3.16 ou superior.
* GTK 3 e seus arquivos de desenvolvimento.
* `pkg-config`.

Em sistemas Ubuntu ou derivados, as dependências podem ser instaladas com:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libgtk-3-dev
```

## 13. Como compilar e executar

Clone o repositório:

```bash
git clone https://github.com/Eduardo734-ai/Trabalho-Teleinformatica-e-Redes-1.git
```

Entre na pasta do projeto:

```bash
cd Trabalho-Teleinformatica-e-Redes-1
```

Configure a compilação com CMake:

```bash
cmake -S . -B build
```

Compile o simulador:

```bash
cmake --build build
```

Execute o programa:

```bash
./build/simulador
```

## 14. Exemplo de utilização

| Parâmetro                  | Valor                  |
| -------------------------- | ---------------------- |
| Mensagem                   | Olá, TR1!              |
| Tamanho máximo de quadro   | 4                      |
| Tipo de enquadramento      | Contagem de caracteres |
| Tipo de detecção/correção  | CRC-32                 |
| Modulação digital          | NRZ-Polar              |
| Modulação analógica        | Nenhuma                |
| Ruído                      | x = 0, σ = 0           |

A mensagem tem 10 bytes (o "á" ocupa 2 bytes em UTF-8) e é dividida em 3 quadros. Sem ruído, o receptor aceita os 3 quadros e mostra `Olá, TR1!`.

Para observar o efeito do ruído, aumente o desvio-padrão aos poucos (por exemplo, 0,3, 0,4 e 0,5) e compare os métodos de detecção e correção: com CRC-32, quadros com erro são descartados; com Hamming, erros de 1 bit por quadro são corrigidos.

## 15. Tratamento de erros e limitações

O simulador trata situações como:

* Quadros incompletos, com contagem inválida ou com flags ausentes.
* Sequências de escape ou inserção de bits inválidas.
* Erros detectados por paridade, checksum ou CRC-32, com descarte do quadro.
* Erros não corrigíveis pelo Hamming (síndrome apontando posição inexistente).
* Valores inválidos para o ruído e configurações fora dos limites.

Algumas características do projeto devem ser consideradas:

* O simulador representa uma comunicação em software, sem transmissão por dispositivos físicos de rede.
* O transmissor e o receptor usam a mesma configuração geral e as mesmas referências de portadora (demodulação coerente).
* Na contagem de caracteres, uma contagem corrompida faz o receptor perder o sincronismo e descartar o restante do fluxo.
* O código de Hamming corrige 1 bit por quadro; com mais erros no mesmo quadro, a correção não é garantida.
* A paridade e o checksum possuem limitações próprias de detecção de erros.

## 16. Decisões de projeto

Pontos que o enunciado deixa em aberto e como foram resolvidos:

* **Tamanho máximo de quadro:** conta apenas os bytes de dados (carga útil), sem cabeçalho e EDC; vai de 1 a 250 bytes.
* **Tamanho do EDC:** usado pelo checksum (8, 16 ou 32 bits). Os demais métodos têm tamanho fixo ou calculado.
* **Ordem do enlace:** o EDC é calculado antes do enquadramento, que fica por fora, para que o receptor consiga separar os quadros de um fluxo contínuo.
* **Modulação por portadora:** o modulador recebe NRZ-Polar, como indica a Figura 1.
* **Entrelaçamento:** quadros de tamanho fixo, definidos pela configuração geral.
* **32-QAM:** constelação em cruz (grade 6 × 6 sem os cantos).

## 17. Organização e desenvolvimento

O projeto foi estruturado de forma modular, separando a aplicação, a camada de enlace, a camada física, o meio de comunicação, a rotina principal e a interface gráfica.

Durante o desenvolvimento, os algoritmos foram verificados individualmente e, depois, integrados no fluxo completo de transmissão e recepção.

## 18. Contexto acadêmico

Este projeto foi desenvolvido como trabalho acadêmico da disciplina de **Teleinformática e Redes 1**, da **Universidade de Brasília (UnB)**.

Seu propósito é demonstrar, por meio de implementações próprias, o funcionamento de diferentes técnicas de transmissão de dados, enquadramento, modulação e controle de erros estudadas na disciplina.

## 19. Integrantes e contribuidores

O projeto é desenvolvido por um grupo de três integrantes.

| Integrante | Nome completo | E-mail | Perfil do GitHub |
| --- | --- | --- | --- |
| 1 | Carlos Eduardo de Oliveira Cardoso | carloseduardo220805@gmail.com | [@Eduardo734-ai](https://github.com/Eduardo734-ai) |
| 2 | Felipe Maximiano Cotrim | felipefeupudo@gmail.com| [@Felpera935](https://github.com/Felpera935) |
| 3 | Luiz Augusto de Holanda Azevedo | 241024277@aluno.unb.br | [@Luizholand4](https://github.com/luisholand4) |
