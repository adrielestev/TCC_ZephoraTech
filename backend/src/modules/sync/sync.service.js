// Processa a sincronização do ESP32, atualiza estados e devolve comandos.

'use strict';

const env = require('../../config/env');
const { transaction } = require('../../database/db');
const { parseJson, sameState } = require('../../shared/json');
const esp32Repository = require('../esp32/esp32.repository');
const devicesRepository = require('../devices/devices.repository');
const { safeParseState, getExecutionConfig } = require('../devices/device-types');
const automationsService = require('../automations/automations.service');

function sync(esp32, { firmware, devices: reported }) {
  return transaction(() => {
    esp32Repository.touch(esp32.id, firmware ?? null);

    const known = new Map(devicesRepository.listByEsp32(esp32.id).map((d) => [d.channel, d]));
    const changedRegistered = [];

    reported.forEach((item) => {
      const state = item.state === undefined ? null : safeParseState(item.type, item.state);
      const existing = known.get(item.channel);

      if (!existing) {
        devicesRepository.insertDiscovered(esp32.id, {
          channel: item.channel,
          type: item.type,
          name: item.name ?? item.channel,
          currentState: state ? JSON.stringify(state) : null,
        });
        return;
      }
      if (existing.type === item.type && state) {
        if (!sameState(parseJson(existing.current_state), state)) {
          devicesRepository.updateReported(existing.id, JSON.stringify(state));
          if (existing.registration_status === 'registered') changedRegistered.push(existing.id);
        }
      }
    });

    automationsService.evaluateTriggers(changedRegistered);

    const commands = devicesRepository
      .listByEsp32(esp32.id)
      .filter(
        (d) =>
          d.registration_status === 'registered' &&
          d.desired_state !== null &&
          !sameState(parseJson(d.desired_state), parseJson(d.current_state)),
      )
      .map((d) => ({ channel: d.channel, state: parseJson(d.desired_state) }));

    const executions = devicesRepository
      .listByEsp32(esp32.id)
      .filter((d) => d.registration_status === 'registered')
      .map((d) => {
        const executionConfig = getExecutionConfig(d.type, parseJson(d.execution_config));
        return executionConfig ? { channel: d.channel, executionConfig } : null;
      })
      .filter(Boolean);

    return {
      serverTime: new Date().toISOString(),
      pollIntervalMs: env.ESP32_POLL_INTERVAL_MS,
      commands,
      executions,
    };
  });
}

module.exports = { sync };
