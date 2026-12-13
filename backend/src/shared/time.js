// Converte datas entre JavaScript e o formato usado pelo SQLite.

'use strict';

const toSql = (date = new Date()) => date.toISOString().slice(0, 19).replace('T', ' ');
const fromSql = (value) => new Date(`${value.replace(' ', 'T')}Z`);

module.exports = { toSql, fromSql };
