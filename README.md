# Pantheon Secrets

Pantheon Secrets integration with the [Key](https://backdropcms.org/project/key) module.

## Requirements

This module is for you if you meet the following requirements:

* Use PHP >= 8.0

* Part of the Secrets EA Program

* Hosting the Backdrop site on Pantheon's platform

* Have Dashboard access to the platform (necessary to deploy code changes)

* Comfortable using [terminus](https://pantheon.io/docs/terminus)

* Using the [Secrets Manager Plugin](https://github.com/pantheon-systems/terminus-secrets-manager-plugin) to set your secrets.


## What it provides

This module provides [Backdrop CMS](https://backdropcms.org/) integration with the Secrets EA Program in the form of a Key Provider plugin for the [Key](https://backdropcms.org/project/key) module.

## Install

Install and enable the module as usual.

## Usage

1) Use terminus to set some secrets like this:

    ```
    terminus secret:set <site> --scope=web --type=runtime <secret_name> <secret_value>
    ```
    Please note that you should be using scope "web" for secrets to be available to the Backdrop application.

1) Now that the secret is available, you could add the corresponding Key entity: Add a new key through the Key module UI, then select Pantheon Secret as the key provider and your secret name from the dropdown
1) Use the Key where it is needed.
