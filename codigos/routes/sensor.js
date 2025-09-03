const express = require('express');
const router = express.Router();
const SensorData = require('../models/SensorData');

//Rota para receber dados do ESP8266 (POST)
router.post('/', async (req, res) => {
  const { temperatura, umidade, umidadeSolo } = req.body;

  try {
    const newData = new SensorData({ temperatura, umidade, umidadeSolo });
    await newData.save();

    console.log('Dados recebidos e salvos:', newData);

    res.status(201).json({ message: 'Dados salvos com sucesso!' });
  } catch (error) {
    console.error('Erro ao salvar dados:', error);
    res.status(500).json({ error: 'Erro ao salvar dados.' });
  }
});

//Rota para enviar os dados para o frontend (GET)
router.get('/', async (req, res) => {
  try {
    const dados = await SensorData.find().sort({ data: 1 }); // Ordenado pela data
    res.json(dados);
  } catch (error) {
    console.error('Erro ao buscar dados:', error);
    res.status(500).json({ error: 'Erro ao buscar dados.' });
  }
});

module.exports = router;
