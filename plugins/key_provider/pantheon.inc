<?php
/**
 * @file
 * Key provider plugin for Pantheon secrets (Backdrop).
 */

// Declare the plugin to Backdrop’s plugin manager.
$plugin = array(
  'label' => t('Pantheon'),
  'description' => t('Retrieve a key from a Pantheon secret.'),
  'storage method' => 'pantheon',
  'key value' => array(
    'accepted' => FALSE,
    'required' => FALSE,
  ),
  'default configuration' => 'key_provider_pantheon_default_configuration',
  'build configuration form' => 'key_provider_pantheon_build_configuration_form',
  'validate configuration form' => 'key_provider_pantheon_validate_configuration_form',
  'get key value' => 'key_provider_pantheon_get_key_value',
);

/**
 * Default plugin configuration.
 */
function key_provider_pantheon_default_configuration() {
  return array(
    'secret_name' => '',
    'base64_encoded' => FALSE,
  );
}

/**
 * Build the per-key provider settings form.
 */
function key_provider_pantheon_build_configuration_form($form, &$form_state) {
  $config = $form_state['storage']['key_config'];
  $plugin_config = $config['key_provider_settings'] + key_provider_pantheon_default_configuration();

  $options = array();
  if (pantheon_secrets_load_sdk() && class_exists('PantheonSystems\\CustomerSecrets\\CustomerSecrets')) {
    $client = PantheonSystems\CustomerSecrets\CustomerSecrets::create()->getClient();
    foreach ($client->getSecrets() as $secret) {
      $options[$secret->getName()] = $secret->getName();
    }
  }

  $form['secret_name'] = array(
    '#type' => 'select',
    '#title' => t('Secret name'),
    '#options' => $options,
    '#required' => TRUE,
    '#default_value' => $plugin_config['secret_name'],
    '#description' => t('Name of the secret set in Pantheon.'),
  );

  if (!empty($plugin_config['secret_name'])) {
    $masked = '';
    if (pantheon_secrets_load_sdk() && class_exists('PantheonSystems\\CustomerSecrets\\CustomerSecrets')) {
      $client = PantheonSystems\CustomerSecrets\CustomerSecrets::create()->getClient();
      $secret = $client->getSecret($plugin_config['secret_name']);
      if ($secret) {
        $value = $secret->getValue(); // May throw if null in some SDK versions.
        if (is_string($value)) {
          $masked = key_provider_pantheon_mask_secret_value($value);
        }
      }
    }

    $form['secret_value'] = array(
      '#type' => 'textfield',
      '#title' => t('Secret value'),
      '#description' => t('The secret value is hidden for security reasons.'),
      '#disabled' => TRUE,
      '#default_value' => $masked,
    );
  }

  $form['base64_encoded'] = array(
    '#type' => 'checkbox',
    '#title' => t('Base64-encoded'),
    '#default_value' => !empty($plugin_config['base64_encoded']),
  );

  return $form;
}

/**
 * Validate provider settings.
 */
function key_provider_pantheon_validate_configuration_form($form, &$form_state) {
  $name = isset($form_state['values']['secret_name']) ? $form_state['values']['secret_name'] : '';
  if ($name === '' || !pantheon_secrets_load_sdk() || !class_exists('PantheonSystems\\CustomerSecrets\\CustomerSecrets')) {
    form_set_error('secret_name', t('The secret does not exist or the SDK is unavailable.'));
    return;
  }
  $client = PantheonSystems\CustomerSecrets\CustomerSecrets::create()->getClient();
  if (!$client->getSecret($name)) {
    form_set_error('secret_name', t('The secret does not exist or is empty.'));
  }
}

/**
 * Return the key value at usage time.
 *
 * @param array $config
 *   The saved key configuration (`key.key.<id>` config array).
 *
 * @return string|null
 */
function key_provider_pantheon_get_key_value($config) {
  if (empty($config['key_provider_settings']['secret_name'])) {
    return NULL;
  }
  if (!pantheon_secrets_load_sdk() || !class_exists('PantheonSystems\\CustomerSecrets\\CustomerSecrets')) {
    return NULL;
  }
  $client = PantheonSystems\CustomerSecrets\CustomerSecrets::create()->getClient();
  $secret = $client->getSecret($config['key_provider_settings']['secret_name']);
  if (!$secret) {
    return NULL;
  }
  $value = $secret->getValue();
  if (!empty($config['key_provider_settings']['base64_encoded'])) {
    $decoded = base64_decode($value, TRUE);
    if ($decoded !== FALSE) {
      $value = $decoded;
    }
  }
  return $value;
}

/**
 * Mask a secret value, keeping 4/2/1 trailing chars when possible.
 */
function key_provider_pantheon_mask_secret_value($secret_value) {
  $kept_options = array(4, 2, 1);
  $len = strlen($secret_value);
  foreach ($kept_options as $keep) {
    if (($keep + 2) > $len) {
      continue;
    }
    return str_repeat('*', $len - $keep) . substr($secret_value, -$keep);
  }
  // If it still hasn't returned, then keep only 1 char.
  return str_repeat('*', max(0, $len - 1)) . substr($secret_value, -1);
}
