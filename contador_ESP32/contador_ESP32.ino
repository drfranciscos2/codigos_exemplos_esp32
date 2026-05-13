#include <Bounce2.h> // Biblioteca para tratamento de debounce de botões.

// --- Definições de Pinos ---
#define PINO_BOTAO 25 // Pino GPIO onde o botão está conectado.

// --- Criação do Objeto Bounce2::Button ---
// Este objeto gerenciará o debounce para o 'PINO_BOTAO'.
Bounce2::Button pinoBotao; // Declara um objeto da classe Button da biblioteca Bounce2 para gerenciar o botão.

const long tempoDebounce = 50; // Tempo de estabilização do botão em milissegundos (50ms é um bom valor).

// --- Variável para Contagem de Eventos ---
int contadorPressionamentos = 0; // Variável para armazenar o número de vezes que o botão foi pressionado.

// --- Função de Configuração (Executada uma vez ao ligar ou resetar) ---
void setup() {
  // Inicia a comunicação serial a 115200 bits por segundo (bps).
  Serial.begin(115200);
  Serial.println("Contagem de Eventos de Botão com Debounce (ESP32)."); // Mensagem de início.
  Serial.println("Pressione o botão para incrementar o contador."); // Instrução inicial.

  pinoBotao.attach(PINO_BOTAO, INPUT_PULLUP);
  pinoBotao.interval(tempoDebounce); //Define o intervalo de debounce para este botão.
}

// --- Função Loop Principal (Executada repetidamente) ---
void loop() {
  // Isso permite que a biblioteca leia o estado atual do botão e processe a lógica de debounce.
  pinoBotao.update();

  // 'fell()' retorna 'true' apenas uma vez quando o botão é pressionado (transição de HIGH para LOW)
  // e o debounce é concluído.
  if (pinoBotao.fell()) {
    contadorPressionamentos++; // Incrementa o contador a cada pressionamento válido do botão.
    //equivalente a contadorPressionamentos = contadorPressionamentos +1
    
    Serial.print("Botão Pressionado! Contador: "); // Exibe a mensagem.
    Serial.println(contadorPressionamentos); // Exibe o valor atual do contador.
  }

  // A detecção de 'rose()' (botão solto) não é necessária para a contagem de eventos neste exemplo,
  // mas pode ser usada para outras ações se necessário.
  // if (pinoBotao.rose()) {
  //   Serial.println("Botão Solto (Debounced)!");
  // }

  // Outras tarefas do seu programa podem ser executadas aqui sem serem bloqueadas.
  // Por exemplo, ler outros sensores ou controlar outros componentes.
}