// Oferece funções para gerar códigos e calcular hashes e assinaturas.

'use strict';

const crypto = require('node:crypto');
const env = require('../config/env');

const CREDENTIAL_REGEX = /^[A-Za-z0-9_-]{32,128}$/;

const sha256 = (value) => crypto.createHash('sha256').update(value).digest('hex');

const generateCode = () => String(crypto.randomInt(0, 1_000_000)).padStart(6, '0');

const hmacCode = (kind, userId, code) =>
  crypto
    .createHmac('sha256', env.CODE_HMAC_SECRET)
    .update(`${kind}:${userId}:${code}`)
    .digest('hex');

const safeEqualHex = (a, b) => {
  const bufA = Buffer.from(a, 'hex');
  const bufB = Buffer.from(b, 'hex');
  return bufA.length === bufB.length && crypto.timingSafeEqual(bufA, bufB);
};

const passwordFingerprint = (passwordHash) => sha256(passwordHash).slice(0, 16);

module.exports = {
  CREDENTIAL_REGEX,
  sha256,
  generateCode,
  hmacCode,
  safeEqualHex,
  passwordFingerprint,
};
