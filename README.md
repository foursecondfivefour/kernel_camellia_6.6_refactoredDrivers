# kernel_camellia_6.6_refactoredDrivers

Исходники драйверов Redmi Note 10 5G (camellia) для ядра 6.6 находятся в [`downloaded_drivers/`](downloaded_drivers/).

Они разложены по категориям и уровням сложности: от базовых и простых до массивных и сложных. Подробное описание и манифест модулей — в [`downloaded_drivers/README.md`](downloaded_drivers/README.md) и [`downloaded_drivers/modules.csv`](downloaded_drivers/modules.csv).

## Рефакторенные драйверы

В отдельной корневой папке [`refactored/`](refactored/) находятся только драйверы с реальными изменениями относительно vendor-версии. Сейчас это `camellia_cpumaxfreq`; FS1815 туда не включён, поскольку его переписывание ещё не выполнено. Полные каталоги с Makefile, исходниками и заголовками описаны в [`refactored/README.md`](refactored/README.md).
