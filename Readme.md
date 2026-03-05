# 🌡️ ESP32 Server Monitor: Monitoramento Ambiental via MQTT

![Monitor de Servidor na Parede](assets/20260305_093152.jpg)

Este projeto consiste em um nó de monitoramento IoT desenvolvido com um **ESP32** para coletar dados de temperatura e umidade de um ambiente de servidor. O sistema envia os dados via protocolo **MQTT** para um broker centralizado (integrado a um aplicativo móvel) e fornece diagnósticos em tempo real através de um **display OLED**.

## 🛠️ Hardware e Refatoração

O hardware foi recentemente repaginado para incluir uma interface visual direta e um case de proteção:

-   **Microcontrolador:** ESP32.
    
-   **Sensor de Precisão:** AHT20 (Temperatura e Umidade).
    
-   **Interface Visual:** Display OLED SSD1306 (128x32).

![Módulo Display OLED](assets/20260305_081645.jpg)
    
-   **Case:** Gabinete black com recortes personalizados para o display e saída do sensor.

![Gabinete do Monitor](assets/20260305_081634.jpg)
    

## 🧠 Funcionalidades do Software

O firmware foi desenvolvido em C++ (Arduino IDE) com foco em resiliência e clareza de dados:

-   **Comunicação MQTT:** Publicação de dados em formato JSON para integração facilitada com outros sistemas.
    
-   **Resiliência de Rede:** Verificação constante e reconexão automática tanto para o Wi-Fi quanto para o Broker MQTT.
    
-   **Diagnóstico via OLED:**
    
    -   **W+ / W-:** Indicador de status da conexão Wi-Fi.
        
    -   **B+ / B-:** Indicador de status da conexão com o Broker (Backend).
        
    -   **RH%:** Exibição da umidade relativa do ar.
        
    -   **Temp:** Exibição da temperatura em fonte de grande escala para leitura rápida.
        

## 🚥 Lógica do Display

A interface do OLED foi projetada para fornecer informações rápidas sem a necessidade de acessar o aplicativo:

**Elemento**

**Descrição**

**Temperatura**

Exibida em destaque central (Tamanho 3).

**Umidade**

Localizada no topo central.

**Canto Superior Esquerdo**

Status do Wi-Fi (`W+` conectado, `W-` desconectado).

**Canto Superior Direito**

Status do Broker MQTT (`B+` ativo, `B-` inativo).

## 📂 Estrutura do Código

-   `setup()`: Inicializa o barramento I2C, o sensor AHT20, o display OLED e estabelece as conexões iniciais.
    
-   `loop()`: Realiza a leitura dos sensores a cada 2 segundos, atualiza o display e publica o JSON no broker.
    
-   `publicar()`: Garante a saúde das conexões antes de realizar o envio de pacotes.
    

## 🤝 Contexto Acadêmico

Este projeto integra meus estudos de **Sistemas Embarcados** no 3º semestre de **Engenharia da Computação** com a especialização em **Data Science**. O objetivo é criar uma base sólida de coleta de dados (IoT) para futuras análises preditivas de temperatura em ambientes críticos.

----------

**Autor:** Felipe Rossetto Pellizzari

**LinkedIn:** https://www.linkedin.com/in/felipe-pelissari/