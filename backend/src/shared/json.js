// Oferece funções para interpretar e comparar dados JSON.

'use strict';

const parseJson = (value) => {
  if (value === null || value === undefined) return null;
  try {
    return JSON.parse(value);
  } catch {
    return null;
  }
};

const canonical = (value) => {
  if (value === null || value === undefined) return 'null';
  const sorted = Object.entries(value).sort(([a], [b]) => {
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
  });
  return JSON.stringify(Object.fromEntries(sorted));
};

const sameState = (a, b) => canonical(a) === canonical(b);

const isSubset = (condition, state) =>
  state !== null &&
  state !== undefined &&
  Object.entries(condition).every(([k, v]) => state[k] === v);

module.exports = { parseJson, sameState, isSubset };
