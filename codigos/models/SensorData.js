const mongoose = require('mongoose');

const sensorDataSchema = new mongoose.Schema({
  temperatura: Number,
  umidade: Number,
  umidadeSolo: Number,
  data: { type: Date, default: Date.now }
});

module.exports = mongoose.model('SensorData', sensorDataSchema);
