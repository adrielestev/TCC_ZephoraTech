// Valida os dados das requisições e os disponibiliza em req.valid.

'use strict';

const validate = (schemas) => (req, _res, next) => {
  req.valid = {};
  for (const part of ['params', 'query', 'body']) {
    if (schemas[part])
      req.valid[part] = schemas[part].parse(part === 'body' ? (req.body ?? {}) : req[part]);
  }
  next();
};

module.exports = validate;
