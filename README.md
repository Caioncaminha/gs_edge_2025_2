# EcoWork Monitor - Global Solution IoT 2025

**Integrantes:**
*   Caio Nascimento Caminha - RM564789
*   Giovana Rosatti Parreira - RM562275

## Descrição do Problema
Com o aumento do trabalho remoto e híbrido, muitos profissionais sofrem com ambientes inadequados (temperatura/umidade ruins) e falta de ergonomia (ficar sentado por muito tempo). Isso afeta a saúde, o bem-estar e a produtividade.

## Solução Proposta: EcoWork Monitor
O **EcoWork Monitor** é uma solução IoT baseada em ESP32 que monitora continuamente o ambiente de trabalho.
*   **Sensores:** DHT22 (Clima) e HC-SR04 (Presença/Distância).
*   **Atuadores:** LEDs para feedback visual imediato.
*   **Conectividade:** Envia dados via MQTT para um Dashboard Web em tempo real.

O sistema alerta o usuário se o ambiente estiver insalubre ou se ele precisar fazer uma pausa.

## Instruções de Uso

### 1. Simulação Wokwi
1.  Acesse o [Wokwi](https://wokwi.com/).
2.  Crie um novo projeto ESP32.
3.  Copie o conteúdo de `diagram.json` para a aba `diagram.json` no Wokwi.
4.  Copie o conteúdo de `sketch.ino` para a aba `sketch.ino` no Wokwi.
5.  Instale as bibliotecas necessárias no Library Manager do Wokwi (se necessário, mas o código usa `DHTesp` e `PubSubClient` que são comuns).
    *   **Nota:** No Wokwi, adicione `DHT sensor library for ESPx` e `PubSubClient` no arquivo `libraries.txt` se não estiverem disponíveis automaticamente.
6.  Inicie a simulação.

### 2. Dashboard
1.  Abra o arquivo `dashboard/index.html` em qualquer navegador moderno.
2.  Aguarde a conexão com o Broker MQTT (`test.mosquitto.org`).
3.  Assim que o Wokwi publicar dados, eles aparecerão na tela.

## Explicação Técnica (MQTT)

*   **Broker:** `test.mosquitto.org` (Porta 1883 para ESP32, 8080/WS para Dashboard).
*   **Tópico:** `ecowork/monitor/data`
*   **Payload (JSON):**
    ```json
    {
      "temp": 25.5,
      "hum": 60.0,
      "dist": 50.0,
      "presence": "Detected",
      "status": "OK"
    }
    ```
    *   O ESP32 publica neste tópico a cada 2 segundos.
    *   O Dashboard assina este tópico para atualizar a interface.

## Link da Simulação Wokwi
https://wokwi.com/projects/448167807563020289

## Protótipo
![Protótipo](prot4.png)

## Link do Vídeo Explicativo
https://youtu.be/KOxjugb9b3c
