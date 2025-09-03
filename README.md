# INE5670 - Desenvolvimento de Sistemas Móveis e Embarcados (Monitor de umidade do solo)

## ℹ️ Sobre o Repositório
Repositório contendo o projeto final desenvolvido para a disciplina **INE5670 - Desenvolvimento de Sistemas Móveis e Embarcados** da Universidade Federal de Santa Catarina (UFSC). O sistema implementa uma solução IoT para monitoramento de plantas com sensores de umidade do solo, temperatura e umidade do ar.

## 🎯 Objetivo Geral
Desenvolver um sistema embarcado e móvel que permita:
- Monitoramento em tempo real da umidade do solo, temperatura e umidade do ar
- Alertas automáticos quando a planta necessita de irrigação
- Interface web responsiva para visualização dos dados
- Armazenamento histórico dos dados coletados
- Integração entre hardware (ESP8266) e software (Node.js + MongoDB)

## 📋 Funcionalidades Principais

### Módulo Embarcado (ESP8266)
- **Leitura de sensores**: DHT11 (temperatura e umidade) e sensor de umidade do solo
- **Controle de LEDs**: Indicadores visuais do estado da umidade
- **Comunicação Wi-Fi**: Conexão com backend para envio de dados
- **Processamento local**: Cálculo de percentuais e tomada de decisão básica

### Módulo Backend (Node.js + Express)
- **API REST**: Endpoints para receber e fornecer dados dos sensores
- **Armazenamento**: Persistência em MongoDB dos dados históricos
- **Middleware**: CORS e parsing de JSON para comunicação com frontend

### Módulo Frontend (HTML + Tailwind CSS + Chart.js)
- **Dashboard responsivo**: Visualização em tempo real dos dados
- **Gráficos interativos**: Histórico de temperatura com Chart.js
- **Alertas inteligentes**: Notificações sobre necessidade de irrigação
- **Atualização automática**: Polling a cada 15 segundos

## 🏗️ Arquitetura do Sistema

### Sistema Embarcado
- **Microcontrolador**: ESP8266
- **Sensores**: DHT11 (temperatura/umidade) e sensor analógico de umidade do solo
- **Atuadores**: LEDs indicadores (verde/vermelho)
- **Comunicação**: Wi-Fi com protocolo HTTP

### Backend API
- **Runtime**: Node.js com Express
- **Banco de dados**: MongoDB com Mongoose ODM
- **Estrutura**: 
  ```
  ├── app.js          # Servidor principal
  ├── models/         # Modelos de dados (SensorData)
  └── routes/         # Rotas da API (/api/sensores)
  ```

### Frontend Web
- **Tecnologias**: HTML5, Tailwind CSS, Chart.js
- **Design**: Interface responsiva e moderna
- **Funcionalidades**: Dashboard com cards de dados, gráfico temporal e alertas

## 🛠️ Tecnologias Utilizadas

### Hardware
- **ESP8266** (NodeMCU ou similar)
- **Sensor DHT11** (temperatura e umidade)
- **Sensor de umidade do solo** (analógico)
- **LEDs** (vermelho e verde)
- **Resistores** e protoboard

### Software
- **Arduino IDE** com ESP8266 core
- **Node.js** + Express.js
- **MongoDB** + Mongoose
- **HTML5** + Tailwind CSS + Chart.js
- **Bibliotecas Arduino**: DHT.h, ESP8266WiFi.h, ESP8266HTTPClient.h

## 📦 Estrutura do Projeto

```
.
├── Front Mobile Bruno e Jonathan.html  # Interface web
├── app.js                              # Servidor Node.js principal
├── models/
│   └── SensorData.js                   # Modelo Mongoose para dados dos sensores
├── package.json                        # Dependências Node.js
├── package-lock.json                   
└── routes/
    └── sensor.js                       # Rotas da API para sensores
```

## 🔧 Como Executar

### Pré-requisitos
- Node.js instalado
- MongoDB instalado e executando
- Arduino IDE com suporte ESP8266
- Hardware: ESP8266, sensores DHT11 e umidade do solo, LEDs

### Configuração do Backend
```bash
# Instalar dependências
npm install

# Configurar variáveis de ambiente (criar arquivo .env)
MONGO_URI=mongodb://localhost:27017/plantmonitor
PORT=3000

# Executar servidor
node app.js
```

### Configuração do Hardware
1. Conectar sensores ao ESP8266:
   - DHT11: Pino D7 (GPIO13)
   - Sensor umidade solo: Pino A0
   - LED verde: Pino D6 (GPIO12)
   - LED vermelho: Pino D5 (GPIO14)

2. Carregar sketch no ESP8266:
   - Abrir `sketch_apr13a_back.ino` na Arduino IDE
   - Configurar credenciais Wi-Fi
   - Definir IP do servidor backend
   - Fazer upload para a placa

### Acesso ao Frontend
Abrir o arquivo `Front Mobile Bruno e Jonathan.html` em um navegador web ou servir via servidor HTTP.

## 👨‍🏫 Disciplina
**INE5670 - Desenvolvimento de Sistemas Móveis e Embarcados**  
Universidade Federal de Santa Catarina - Centro Tecnológico  
Departamento de Informática e Estatística

### Professor
Alex Sandro Roschildt Pinto (a.r.pinto@ufsc.br)

### Alunos
- Jonathan Moraes Pereira (23205205)
- Bruno Scheidemantel Ganzo (22100894)

*Projeto acadêmico desenvolvido para fins educacionais - UFSC 2025*
