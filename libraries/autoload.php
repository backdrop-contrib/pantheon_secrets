<?php
/**
 * @file
 * Module-local minimal PSR-4 autoloader for Pantheon Customer Secrets SDK.
 */

spl_autoload_register(function ($class) {
  $prefix = 'PantheonSystems\\CustomerSecrets\\';
  $baseDir = __DIR__ . '/pantheon-systems/customer-secrets-php-sdk/src/';

  $len = strlen($prefix);
  if (strncmp($prefix, $class, $len) !== 0) {
    return; // Not our namespace.
  }

  $relative = substr($class, $len);
  $file = $baseDir . str_replace('\\', '/', $relative) . '.php';

  if (is_readable($file)) {
    require $file;
  }
});
