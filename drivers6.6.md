# Драйверы Redmi Note 10 5G (camellia) на ядре 6.6

Ядро 6.6.30, образ `TWRP-3.7.1_12-camellia-kernel-6.6.30-fs1815.img`. Загружено **272 модуля**. Список с телефона (`lsmod66.txt`) полностью совпадает с тем, что лежит в образе.

Та же таблица с размерами, числом строк, устройствами в dtb и зависимостями лежит в `drivers-6.6.csv`.

## Где что хранится

| Что | Где |
|---|---|
| Модули на телефоне | раздел `boot`, внутри рамдиска: `/lib/modules/<имя>.ko`. Видно в TWRP; в Android эта папка после загрузки пропадает |
| Порядок загрузки | там же, `modules.load`; зависимости в `modules.dep` |
| Какие загружены сейчас | `lsmod` или `/sys/module/` |
| Описание железа | dtb внутри того же образа |
| Прошивки чипов | `/vendor/firmware/`; для тача есть копия в рамдиске |
| Исходники | репозиторий `SantiPT007/kernel_xiaomi_mt6833`, коммит `12ed2c55f068` |
| Наш драйвер динамика | `/home/user/fs1815/src/` и патч `/home/user/fs1815/fs1815-rewrite-6.6.patch` |

Сокращения путей в исходниках:

| Знак | Папка |
|---|---|
| `D/` | `kernel_device_modules-6.6/` |
| `~/` | `kernel_device_modules-6.6/drivers/misc/mediatek/` |
| `V/` | `vendor/mediatek/kernel_modules/` |
| без знака | корень ядра |

В `lsmod` вместо дефиса всегда подчёркивание: файл `mtk-mmc.ko` виден как `mtk_mmc`.

## Главное железо

«Проверено» значит, что это видно по твоим словам или по логу из TWRP. Остальное загружено, но работу я не проверял.

| Что | Чип | Модуль | Исходник | Где подключён | Проверено |
|---|---|---|---|---|---|
| Экран | NT36672C Truly | `panel-nt36672c-truly-fhdp-dsi-vdo-90hz` | `D/drivers/gpu/drm/panel/panel-nt36672c-truly-fhdp-dsi-vdo-90hz.c` | DSI | да |
| Контроллер дисплея | MT6833 | `mediatek-drm` | `D/drivers/gpu/drm/mediatek/mediatek_v2/mtk_drm_drv.c` | в процессоре | да |
| Питание матрицы |  | `camellia-lcm-bias` | `D/drivers/gpu/drm/panel/camellia-lcm-bias.c` | I2C6, 0x3e | нет |
| Подсветка, вариант 1 | KTD3136/3137 | `camellia-ktd3136` | `D/drivers/misc/camellia_backlight/ktd3136_bl.c` | I2C6, 0x37 | какой чип, не знаю |
| Подсветка, вариант 2 | LM3697 | `camellia-ti-lmu` | `D/drivers/misc/camellia_backlight/camellia-ti-lmu.c` | I2C6, 0x36 | какой чип, не знаю |
| Тач | NT36672C | `camellia-nt36672c-ts` | `D/drivers/input/touchscreen/camellia_nt36672c/nt36xxx.c` | SPI4 | да |
| Динамик, вариант 1 | FS1815 | `camellia_fs1815` | `D/sound/soc/mediatek/camellia_fs1815/fs1815.c` | I2C6, 0x34 | звук есть, чип не знаю |
| Динамик, вариант 2 | AW87559 | `camellia_aw87559` | `D/sound/soc/mediatek/camellia_aw87559/aw87559.c` | I2C6, 0x58 | звук есть, чип не знаю |
| Звуковой блок | MT6833 | `snd-soc-mt6833-afe` | `D/sound/soc/mediatek/mt6833/mt6833-afe-pcm.c` | в процессоре | да |
| Кодек | MT6359 | `snd-soc-mt6359` | `D/sound/soc/codecs/mt6359.c` | в чипе питания | да |
| Гнездо наушников | MT6359 | `mt6359p-accdet` | `D/sound/soc/codecs/mt6359p-accdet.c` | в чипе питания | нет |
| Основная камера | OV48B | `imgsensor_isp6s_mon` | папки `ov48b_*` | I2C2, 0x36 | нет |
| Фронтальная камера | OV8856 | `imgsensor_isp6s_mon` | папки `ov8856_*` | I2C4, 0x10 | нет |
| Датчик глубины | GC02M1B | `imgsensor_isp6s_mon` | папки `gc02m1b_*` | I2C9, 0x37 | нет |
| Макрокамера, если есть | HI259H или OV02B10 | `imgsensor_isp6s_mon` | папки `hi259h_*`, `ov02b10_*` | I2C8, 0x38 | нет |
| Автофокус | чип выбирает прошивка | `camellia_main_lens` | `~/lens/camellia_main/main_lens.c` | I2C2, 0x0c | нет |
| Вспышка | MT6360 | `leds-mt6360` | `D/drivers/leds/leds-mt6360.c` | I2C5, 0x34 | нет |
| Видеокарта | Mali Valhall | `mali_kbase_mt6833_r49` | `V/gpu/gpu_mali/mali_avalon/mali-r49p1/drivers/gpu/arm/midgard/mali_kbase_core_linux.c` | в процессоре | нет |
| Видеокодек | MT6833 | `camellia-vcodec` | `D/drivers/media/platform/camellia_vcodec/camellia_vcodec_main.c` | в процессоре | нет |
| Wi-Fi | встроенный | `wlan_drv_gen4m_6833` | `V/connectivity/wlan/core/gen4m/os/linux/gl_init.c` | в процессоре | нет |
| Bluetooth | встроенный | `bt_drv_connac1x` | `V/connectivity/bt/mt66xx/wmt/stp_chrdev_bt.c` | через `wmt_drv` | нет |
| GPS | встроенный | `gps_drv` | `V/connectivity/gps/gps_stp/stp_chrdev_gps.c` | через `wmt_drv` | нет |
| Модем | встроенный | `ccci_md_all` | `~/eccci/ccci_modem.c` | в процессоре | нет |
| Датчики | через сопроцессор SCP | `nanohub` | `~/sensor/2.0/mtk_nanohub/mtk_nanohub.c` | SCP | нет, в TWRP SCP не запущен |
| Отпечаток | Goodix или FPC1022 | `camellia_goodix_fp` | `D/drivers/input/fingerprint/camellia_goodix/gf_spi_tee.c` | SPI5 | нет |
| NFC, если есть | ST21NFC | `st21nfc` | `~/nfc/st21nfc/st21nfc.c` | I2C7, 0x08 | нет |
| ИК-порт | светодиод | `mtk_irtx_pwm` | `~/irtx/mtk_irtx_pwm.c` | GPIO 25 | нет |
| Вибро | мотор | `regulator-vibrator` | `D/drivers/leds/regulator-vibrator.c` | питание от MT6359P | да |
| Питание и громкость «+» | MT6359P | `mtk-pmic-keys` | `D/drivers/input/keyboard/mtk-pmic-keys.c` | в чипе питания | нет |
| Громкость «−» | MT6833 | `mtk-kpd` | `D/drivers/input/keyboard/mtk-kpd.c` | в процессоре | нет |
| Зарядка | MT6360 | `mt6360_pmu_chg` | `D/drivers/power/supply/mt6360_pmu_chg.c` | I2C5, 0x34 | да |
| Алгоритм зарядки |  | `mtk_charger_framework` | `D/drivers/power/supply/mtk_charger.c` |  | да |
| Счётчик батареи | MT6359P | `mt6359p_battery` | `D/drivers/power/supply/mt6359p-gauge.c` | в чипе питания | да |
| Type-C | MT6360 | `tcpc_mt6360` | `~/typec/tcpc/tcpc_mt6360.c` | I2C5, 0x4e | да |
| USB 2.0 | MUSB | `musb_hdrc` | `~/usb/usb20/musb_core.c` | в процессоре | да |
| Память телефона | UFS | `ufs-mediatek-mod` | `D/drivers/ufs/ufs-mediatek.c` | в процессоре | да, Android загрузился |
| Карта памяти | SD | `mtk-mmc` | `D/drivers/mmc/host/mtk-mmc.c` | в процессоре | нет |
| Главный чип питания | MT6359P | `mt6397` | `D/drivers/mfd/mt6397-core.c` | линия PWRAP | да |
| Питание модема | MT6315 | `mt6315-regulator` | `D/drivers/regulator/mt6315-regulator.c` | SPMI | нет |
| Температура | все датчики | `thermal_monitor` | `~/thermal/v5/mtk_thermal_monitor.c` |  | нет |
| Защищённая среда | Microtrust | `isee` | `D/drivers/tee/teei/400/tz_driver/teei_client_main.c` |  | нет |

Драйверы самих камер лежат в `~/imgsensor/src/mt6853/camera_project/camellian/`, по папке на сенсор и поставщика. Общая часть в `~/imgsensor/src/common/v1_1/`.

YouTube у тебя работал, значит интернет был. Через Wi-Fi или через модем, я не знаю, поэтому оба отмечены «нет».

## Драйверы, сделанные под этот телефон

Их перенесли со старого ядра 4.14 или написали специально. Это первые кандидаты, чтобы переписывать начисто.

| Модуль | Что делает | Папка или файл | Строк `.c` | Переписан |
|---|---|---|---|---|
| `camellia-lcm-bias` | питание матрицы ±; ещё сообщает остальным, какая стоит подсветка | `D/drivers/gpu/drm/panel/camellia-lcm-bias.c` | 173 | нет |
| `camellia-ktd3136` | чип подсветки KTD3136/3137 | `D/drivers/misc/camellia_backlight/ktd3136_bl.c` | 1323 | нет |
| `camellia-ti-lmu` | чип подсветки LM3697, основа | `D/drivers/misc/camellia_backlight/camellia-ti-lmu.c` | 267 | нет |
| `camellia-lm3697-bl` | чип подсветки LM3697, яркость | `D/drivers/misc/camellia_backlight/` | 1484 | нет |
| `camellia-nt36672c-ts` | тач Novatek NT36672C/D, твой | `D/drivers/input/touchscreen/camellia_nt36672c/` | 8453 | только на 4.14, на 6.6 ещё старый |
| `camellia-ft8722-ts` | тач FocalTech FT8722 | `D/drivers/input/touchscreen/camellia_ft8722/` | 12425 | нет |
| `camellia-xiaomi-touch` | интерфейс Xiaomi: игровой режим, чувствительность, жесты | `D/drivers/input/touchscreen/camellia_xiaomi_touch/xiaomi_touch.c` | 548 | нет |
| `camellia_fs1815` | усилитель динамика FS1815, vendor-версия | `D/sound/soc/mediatek/camellia_fs1815/` | см. vendor-файлы | нет, переписывание не выполнено |
| `camellia_aw87559` | усилитель динамика AW87559 | `D/sound/soc/mediatek/camellia_aw87559/aw87559.c` | 437 | не нужно, уже короткий |
| `camellia_main_lens` | автофокус основной камеры | `~/lens/camellia_main/` | 15754 | нет |
| `camellia-vcodec` | аппаратное видео: декодер и кодер | `D/drivers/media/platform/camellia_vcodec/` | 15947 | нет |
| `camellia_goodix_fp` | отпечаток: внутри оба датчика, Goodix и FPC1022 | `D/drivers/input/fingerprint/camellia_goodix/` | 2739 | нет |
| `camellia_mt_charger` | старые имена ac и usb для прошивки и ограничение нагрева | `D/drivers/power/supply/` | 565 | нет |
| `camellia_cpumaxfreq` | файл /proc/cpumaxfreq | `D/drivers/misc/camellia_cpumaxfreq/camellia_cpumaxfreq.c` | 38 | частично: cleanup, полный rewrite не выполнен |
| `camellia_ion` | старый интерфейс ION для библиотек прошивки | `D/drivers/misc/camellia_ion/camellia_ion.c` | 910 | нет |
| `camellia_stubs` | заглушки функций, нужны камере и вспышке | `D/drivers/misc/camellia_stubs/camellia_stubs.c` | 81 | нет |

Ещё пять панелей в `D/drivers/gpu/drm/panel/`, примерно по 1050 строк каждая.

## Прошивки, которые читают драйверы

Имена взяты из кода драйверов и из набора файлов crDroid для этого телефона. В твоей прошивке они должны лежать в `/vendor/firmware/`.

| Для чего | Файл | Модуль |
|---|---|---|
| Тач, твоя панель | `nt36672c_tr_02_ts_fw.bin` | `camellia-nt36672c-ts` |
| Тач, другие панели | `nt36672c_tm_01_ts_fw.bin`, `nt36672d_tm_03_ts_fw.bin` | `camellia-nt36672c-ts` |
| Тач FocalTech | `focaltech_ts_fw_tianma.bin` | `camellia-ft8722-ts` |
| Динамик FS1815 | `fs1815.fsm` | `camellia_fs1815` |
| Динамик AW87559 | `aw87559_pid_5a_*.bin`, `aw87xxx_vmax_0.bin` | `camellia_aw87559` |
| Радиомодуль | `WMT_SOC.cfg`, `soc2_2_ram_*.bin` | `wmt_drv` |
| Wi-Fi | `WIFI_RAM_CODE_soc2_2_*.bin`, `wifi.cfg`, `txpowerctrl.cfg` | `wlan_drv_gen4m_6833` |
| FM | `mt6631_fm_*.bin`, `mt6635_fm_*.bin`, `fm_cust.cfg` | `fmradio_drv_mt6631_6635` |
| Камера | `lib3a.ccu` | `ccu_isp6s` |

## Что встроено в само ядро

Этих частей нет в `lsmod`: они внутри `Image`.

| Что | Исходник |
|---|---|
| Прерывания (GICv3) | `drivers/irqchip/irq-gic-v3.c` |
| Таймер процессора | `drivers/clocksource/arm_arch_timer.c` |
| Включение ядер и сон | `drivers/firmware/psci/psci.c`, `drivers/cpuidle/cpuidle-psci.c` |
| Счётчики процессора | `drivers/perf/arm_pmuv3.c` |
| Отладочный порт UART | `drivers/tty/serial/8250/8250_mtk.c` |
| Общий код UFS и карт памяти | `drivers/ufs/core/`, `drivers/mmc/core/` |
| Общий код дисплея и звука | `drivers/gpu/drm/`, `sound/soc/` |
| USB и Type-C, общий код | `drivers/usb/gadget/`, `drivers/usb/typec/` |
| Binder для Android | `drivers/android/binder.c` |
| Проверка разделов | `drivers/md/dm-verity-target.c` |
| Файловые системы | `fs/f2fs/`, `fs/ext4/`, `fs/erofs/` |
| Лог после падения | `fs/pstore/ram.c` |

## Полный список: 272 модуля

| Статус | Что значит | Сколько |
|---|---|---|
| да | в dtb есть устройство для этого драйвера | 150 |
| служебный | своего устройства в dtb нет: помогает другим или запускается сам | 91 |
| один из двух | две микросхемы на выбор, какая стоит у тебя, не знаю | 5 |
| не твой | для телефонов с другим экраном | 5 |
| не нужен | железа нет, или ядро выбирает другой драйвер | 21 |

«Да» не доказывает, что чип есть именно у тебя: dtb один на все версии телефона. Например, NFC стоит не везде.

Удалять «не нужные» просто так нельзя: часть из них нужна другим модулям. Кому именно, записано в CSV.


### Экран и подсветка (20)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mediatek-drm` | контроллер дисплея и DSI, композиция картинки | `D/drivers/gpu/drm/mediatek/mediatek_v2/mtk_drm_drv.c` | да |
| `panel-nt36672c-truly-fhdp-dsi-vdo-90hz` | панель NT36672C Truly, твоя | `D/drivers/gpu/drm/panel/panel-nt36672c-truly-fhdp-dsi-vdo-90hz.c` | да |
| `panel-nt36672c-truly2-fhdp-dsi-vdo-90hz` | панель NT36672C Truly, вторая версия | `D/drivers/gpu/drm/panel/panel-nt36672c-truly2-fhdp-dsi-vdo-90hz.c` | не твой |
| `panel-nt36672c-tianma-fhdp-dsi-vdo-90hz` | панель NT36672C Tianma | `D/drivers/gpu/drm/panel/panel-nt36672c-tianma-fhdp-dsi-vdo-90hz.c` | не твой |
| `panel-nt36672d-tianma-fhdp-dsi-vdo-90hz` | панель NT36672D Tianma | `D/drivers/gpu/drm/panel/panel-nt36672d-tianma-fhdp-dsi-vdo-90hz.c` | не твой |
| `panel-ft8722-tianma-fhdp-dsi-vdo-90hz` | панель FT8722 Tianma | `D/drivers/gpu/drm/panel/panel-ft8722-tianma-fhdp-dsi-vdo-90hz.c` | не твой |
| `camellia-lcm-bias` | питание матрицы ±; ещё сообщает остальным, какая стоит подсветка | `D/drivers/gpu/drm/panel/camellia-lcm-bias.c` | да |
| `mtk_panel_ext` | общий код для панелей MediaTek | `D/drivers/gpu/drm/mediatek/mediatek_v2/mtk_panel_ext.c` | служебный |
| `mtk_disp_notify` | сообщает драйверам, что экран включился или погас | `D/drivers/gpu/drm/mediatek/mediatek_v2/mtk_disp_notify.c` | служебный |
| `mtk_sync` | синхронизация кадров | `D/drivers/gpu/drm/mediatek/mediatek_v2/mtk_sync.c` | служебный |
| `mtk-mml` | новый блок обработки картинки, которого в MT6833 нет | `D/drivers/gpu/drm/mediatek/mml/mtk-mml-driver.c` | не нужен |
| `mediatek-drm-gateic` | питание матрицы на платах MediaTek | `D/drivers/gpu/drm/panel/mtk_drm_gateic.c` | не нужен |
| `leds-mtk` | общий код яркости | `D/drivers/leds/leds-mtk.c` | служебный |
| `leds-mtk-disp` | яркость экрана, её меняет Android | `D/drivers/leds/leds-mtk-disp.c` | да |
| `pwm-mtk-disp` | ШИМ подсветки | `D/drivers/pwm/pwm-mtk-disp.c` | да |
| `camellia-ktd3136` | чип подсветки KTD3136/3137 | `D/drivers/misc/camellia_backlight/ktd3136_bl.c` | один из двух |
| `camellia-ti-lmu` | чип подсветки LM3697, основа | `D/drivers/misc/camellia_backlight/camellia-ti-lmu.c` | один из двух |
| `camellia-lm3697-bl` | чип подсветки LM3697, яркость | `D/drivers/misc/camellia_backlight/ti-lmu-backlight-core.c` | один из двух |
| `drm_display_helper` | общие функции дисплея Linux | `drivers/gpu/drm/display/drm_dp_helper.c` | служебный |
| `drm_dma_helper` | общие функции дисплея Linux | `drivers/gpu/drm/drm_gem_dma_helper.c` | служебный |

### Тач (3)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `camellia-nt36672c-ts` | тач Novatek NT36672C/D, твой | `D/drivers/input/touchscreen/camellia_nt36672c/nt36xxx.c` | да |
| `camellia-ft8722-ts` | тач FocalTech FT8722 | `D/drivers/input/touchscreen/camellia_ft8722/focaltech_core.c` | не твой |
| `camellia-xiaomi-touch` | интерфейс Xiaomi: игровой режим, чувствительность, жесты | `D/drivers/input/touchscreen/camellia_xiaomi_touch/xiaomi_touch.c` | да |

### Звук (11)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mt6833-mt6359p` | звуковая карта: связывает процессор, кодек и динамик | `D/sound/soc/mediatek/mt6833/mt6833-mt6359p.c` | да |
| `snd-soc-mt6833-afe` | звуковой блок процессора | `D/sound/soc/mediatek/mt6833/mt6833-afe-pcm.c` | да |
| `snd-soc-mtk-common` | общий код звука MediaTek | `D/sound/soc/mediatek/common/mtk-afe-platform-driver.c` | служебный |
| `snd-soc-mt6359` | кодек MT6359: микрофоны, наушники | `D/sound/soc/codecs/mt6359.c` | да |
| `mt6359p-accdet` | гнездо наушников и кнопки гарнитуры | `D/sound/soc/codecs/mt6359p-accdet.c` | да |
| `mtk-btcvsd` | звук звонков через Bluetooth | `D/sound/soc/mediatek/common/mtk-btcvsd.c` | да |
| `mtk-afe-external` | связь звука с сопроцессором SCP | `D/sound/soc/mediatek/common/mtk-afe-external.c` | служебный |
| `camellia_fs1815` | усилитель динамика FS1815, наш новый драйвер | `D/sound/soc/mediatek/camellia_fs1815/fs1815.c` | один из двух |
| `camellia_aw87559` | усилитель динамика AW87559 | `D/sound/soc/mediatek/camellia_aw87559/aw87559.c` | один из двух |
| `mtk-sp-spk-amp` | выбор усилителя на платах MediaTek | `D/sound/soc/mediatek/common/mtk-sp-spk-amp.c` | не нужен |
| `snd-soc-rt5509` | усилитель RT5509 | `D/sound/soc/codecs/rt5509.c` | не нужен |

### Камера и вспышка (17)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `imgsensor_isp6s_mon` | все сенсоры камер и чип их питания WL2866 | `~/imgsensor/src/common/v1_1/imgsensor.c` | да |
| `camera_eeprom_isp6s_mon` | заводская калибровка камер | `~/cam_cal/src/common/v2/eeprom_driver.c` | да |
| `camellia_main_lens` | автофокус основной камеры | `~/lens/camellia_main/main_lens.c` | да |
| `camera_isp` | приём кадров с сенсоров | `~/cameraisp/src/isp_6s/camera_isp.c` | да |
| `camera_dip_isp6s` | обработка снимка | `~/cameraisp/dip/isp_6s/camera_dip.c` | да |
| `camera_mfb_isp6s` | склейка нескольких кадров, ночной режим | `~/cameraisp/mfb/isp_6s/camera_mfb.c` | да |
| `camera_dpe_isp60` | карта глубины | `~/cameraisp/dpe/isp_60/camera_dpe.c` | да |
| `camera_rsc_isp6s` | стабилизация видео | `~/cameraisp/rsc/isp_6s/camera_rsc.c` | да |
| `camera_fdvt_isp51` | поиск лиц | `~/cameraisp/fdvt/5.1/camera_fdvt.c` | да |
| `camera_wpe_isp6s` | исправление искажений, блока нет в dtb | `~/cameraisp/wpe/isp_6s/camera_wpe.c` | не нужен |
| `ccu_isp6s` | сопроцессор камеры | `~/ccu/src/isp6s/ccu_drv.c` | да |
| `cam_qos` | скорость памяти для камеры | `~/cameraisp/src/isp_6s/cam_qos.c` | да |
| `archcounter_timesync` | общее время для кадров и датчиков | `~/cam_timesync/archcounter_timesync.c` | служебный |
| `leds-mt6360` | вспышка и фонарик на MT6360 | `D/drivers/leds/leds-mt6360.c` | да |
| `mtk-composite` | связывает вспышку с камерой | `~/flashlight/mtk-composite.c` | да |
| `flashlight` | общий код вспышки MediaTek | `~/flashlight/flashlight-core.c` | да |
| `v4l2-flash-led-class` | общие функции вспышки Linux | `drivers/media/v4l2-core/v4l2-flash-led-class.c` | служебный |

### Видеокарта, видео, картинка (14)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mali_kbase_mt6833_r49` | видеокарта Mali, версия r49p1 | `V/gpu/gpu_mali/mali_avalon/mali-r49p1/drivers/gpu/arm/midgard/mali_kbase_core_linux.c` | да |
| `ged` | управление графикой MediaTek | `D/drivers/gpu/mediatek/ged/src/ged_main.c` | да |
| `mtk_gpu_hal` | общие функции видеокарты | `D/drivers/gpu/mediatek/hal/mtk_gpu_utility.c` | служебный |
| `mtk_gpu_qos` | скорость памяти для видеокарты | `D/drivers/gpu/mediatek/gpu_bm/gpu_bm.c` | служебный |
| `mtk_gpufreq_mt6833` | частоты и напряжение видеокарты | `D/drivers/gpu/mediatek/gpufreq/v2_legacy/gpufreq_mt6833.c` | да |
| `mtk_gpufreq_wrapper_legacy` | общий код частот видеокарты | `D/drivers/gpu/mediatek/gpufreq/v2_legacy/gpufreq_v2_legacy.c` | да |
| `camellia-vcodec` | аппаратное видео: декодер и кодер | `D/drivers/media/platform/camellia_vcodec/camellia_vcodec_main.c` | да |
| `mtk_jpeg` | аппаратный JPEG | `D/drivers/media/platform/mtk-jpeg/mtk_jpeg_core.c` | да |
| `mdp_drv_mt6833` | масштаб и поворот картинки | `~/mdp/mdp_driver.c` | да |
| `cmdq_helper_inf` | помощник для mdp | `~/mdp/cmdq_helper_inf.c` | служебный |
| `mtk-cmdq-drv-ext` | очередь команд для дисплея, камеры и видео | `~/cmdq/mailbox/mtk-cmdq-mailbox-ext.c` | да |
| `cmdq-platform-mt6833` | настройки этой очереди для MT6833 | `~/cmdq/mailbox/cmdq-platform-mt6833.c` | служебный |
| `cmdq-sec-drv` | то же для защищённого видео | `~/cmdq/mailbox/cmdq-sec-mailbox.c` | да |
| `widevine_driver` | защищённое видео Widevine | `~/widevine_drm/widevine_driver.c` | да |

### Wi-Fi, Bluetooth, GPS, FM (11)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `wmt_drv` | общий драйвер встроенного радиомодуля | `V/connectivity/common/common_main/linux/wmt_dev.c` | да |
| `wlan_drv_gen4m_6833` | Wi-Fi | `V/connectivity/wlan/core/gen4m/os/linux/gl_init.c` | да |
| `wmt_chrdev_wifi` | включение Wi-Fi | `V/connectivity/wlan/adaptor/build/connac1x/wmt_cdev_wifi.c` | служебный |
| `bt_drv_connac1x` | Bluetooth | `V/connectivity/bt/mt66xx/wmt/stp_chrdev_bt.c` | служебный |
| `gps_drv` | GPS | `V/connectivity/gps/gps_stp/stp_chrdev_gps.c` | да |
| `fmradio_drv_mt6631_6635` | FM-радио, работает через wmt_drv | `V/connectivity/fmradio/core/fm_module.c` | служебный |
| `btif_drv` | линия связи с радиомодулем | `~/btif/common/mtk_btif.c` | да |
| `connadp` | прослойка между ядром и радиомодулем | `~/connectivity/power_throttling/adapter.c` | служебный |
| `conn_md_drv` | связь радиомодуля с модемом | `~/conn_md/conn_md.c` | служебный |
| `cfg80211` | общий код Wi-Fi из Linux | `net/wireless/core.c` | служебный |
| `rfkill` | режим полёта | `net/rfkill/core.c` | служебный |

### Модем (10)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `ccci_md_all` | запуск модема и связь с ним | `~/eccci/ccci_modem.c` | да |
| `ccci_util_lib` | общие функции модема | `~/ccci_util/ccci_util_lib_fo.c` | служебный |
| `ccci_dpmaif` | мобильный интернет, быстрый канал | `~/eccci/hif/ccci_dpmaif_com.c` | да |
| `ccci_ccif` | управляющий канал модема | `~/eccci/hif/ccci_hif_ccif.c` | да |
| `ccci_cldma` | старый канал, на MT6833 не нужен | `~/eccci/hif/ccci_hif_cldma.c` | не нужен |
| `ccci_auxadc` | напряжения для модема | `~/eccci/ccci_auxadc.c` | да |
| `ccmni` | сетевые интерфейсы мобильного интернета | `~/ccmni/ccmni.c` | служебный |
| `mddp` | раздача мобильного интернета по Wi-Fi в обход процессора | `~/mddp/ctrl/mddp_if.c` | служебный |
| `rps_perf` | распределяет сетевые пакеты по ядрам | `~/rps/rps_perf.c` | служебный |
| `mtk_mdpm_v1` | расчёт мощности модема | `~/mdpm_v1/mtk_mdpm_common_v2.c` | служебный |

### Отпечаток, NFC, ИК, вибро, кнопки (7)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `camellia_goodix_fp` | отпечаток: внутри оба датчика, Goodix и FPC1022 | `D/drivers/input/fingerprint/camellia_goodix/gf_spi_tee.c` | да |
| `st21nfc` | NFC ST21NFC | `~/nfc/st21nfc/st21nfc.c` | да |
| `mtk_irtx_pwm` | ИК-порт | `~/irtx/mtk_irtx_pwm.c` | да |
| `mtk-pwm` | ШИМ, нужен ИК-порту | `~/pwm/mtk_pwm.c` | да |
| `regulator-vibrator` | вибромотор | `D/drivers/leds/regulator-vibrator.c` | да |
| `mtk-pmic-keys` | кнопки питания и громкости «+» | `D/drivers/input/keyboard/mtk-pmic-keys.c` | да |
| `mtk-kpd` | кнопка громкости «−» | `D/drivers/input/keyboard/mtk-kpd.c` | да |

### Датчики и сопроцессоры (11)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `nanohub` | датчики движения, света и другие, через SCP | `~/sensor/2.0/mtk_nanohub/mtk_nanohub.c` | служебный |
| `hf_manager` | передаёт данные датчиков в Android | `~/sensor/2.0/core/hf_manager.c` | служебный |
| `scp` | сопроцессор датчиков | `~/scp/rv/scp_helper.c` | да |
| `sspm` | сопроцессор питания | `~/sspm/v2/sspm_helper.c` | да |
| `mcupm` | сопроцессор управления ядрами | `~/mcupm/v2/mcupm_driver.c` | да |
| `mtk_tinysys_ipi` | сообщения между ядром и сопроцессорами | `D/drivers/soc/mediatek/mtk_tinysys_ipi.c` | служебный |
| `mtk-mbox` | почтовые ящики для этих сообщений | `D/drivers/soc/mediatek/mtk-mbox.c` | служебный |
| `mtk_rpmsg_mbox` | то же через rpmsg | `D/drivers/rpmsg/mtk_rpmsg_mbox.c` | служебный |
| `mtk-mbox-mailbox` | другой вариант почтового ящика | `D/drivers/mailbox/mtk-mbox-mailbox.c` | не нужен |
| `mtk-ise-mailbox` | почтовый ящик блока iSE, которого здесь нет | `D/drivers/mailbox/mtk-ise-mailbox.c` | не нужен |
| `ise_lpm` | питание блока iSE, которого здесь нет | `~/ise_lpm/ise_lpm.c` | не нужен |

### Зарядка, батарея, Type-C (18)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mt6360_pmu_chg` | чип зарядки MT6360 | `D/drivers/power/supply/mt6360_pmu_chg.c` | да |
| `mtk_charger_framework` | алгоритм зарядки: ток, температура, защита | `D/drivers/power/supply/mtk_charger.c` | да |
| `mtk_pd_charging` | быстрая зарядка по PD | `D/drivers/power/supply/mtk_pd.c` | да |
| `mtk_pd_adapter` | переговоры с блоком питания PD | `D/drivers/power/supply/mtk_pd_adapter.c` | да |
| `mtk_chg_type_det` | определяет тип зарядки | `D/drivers/power/supply/mtk_chg_type_det.c` | да |
| `mtk_hvbpc` | зарядка высоким напряжением, чипа для неё нет | `D/drivers/power/supply/mtk_hvbp.c` | не нужен |
| `mtk_charger_algorithm_class` | общий код алгоритмов | `D/drivers/power/supply/mtk_charger_algorithm_class.c` | служебный |
| `charger_class` | общий код зарядных чипов | `D/drivers/power/supply/charger_class.c` | служебный |
| `adapter_class` | общий код блоков питания | `D/drivers/power/supply/adapter_class.c` | служебный |
| `camellia_mt_charger` | старые имена ac и usb для прошивки и ограничение нагрева | `D/drivers/power/supply/camellia_mt_charger_psy.c` | да |
| `mt6359p_battery` | счётчик заряда в PMIC | `D/drivers/power/supply/mt6359p-gauge.c` | да |
| `mtk_battery_manager` | проценты батареи | `D/drivers/power/supply/mtk-battery-manager.c` | да |
| `mt6360-adc` | измеряет ток и напряжение зарядки | `D/drivers/iio/adc/mt6360-adc.c` | да |
| `tcpc_mt6360` | разъём Type-C | `~/typec/tcpc/tcpc_mt6360.c` | да |
| `tcpc_class` | общий код Type-C и PD | `~/typec/tcpc/tcpci_core.c` | служебный |
| `tcpci_late_sync` | поздний запуск Type-C | `~/typec/tcpc/tcpci_late_sync.c` | служебный |
| `rt_pd_manager` | передаёт события PD зарядке и USB | `~/typec/tcpc/rt_pd_manager.c` | да |
| `pd_dbg_info` | журнал PD | `~/typec/tcpc/pd_dbg_info.c` | служебный |

### USB (10)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `musb_hdrc` | контроллер USB 2.0 | `~/usb/usb20/musb_core.c` | да |
| `musb_main` | запускает этот контроллер | `~/usb/usb20/musb_main/musb.c` | служебный |
| `phy-mtk-tphy` | физический уровень USB | `D/drivers/phy/mediatek/phy-mtk-tphy.c` | да |
| `phy-generic` | общий код, нужен musb_hdrc | `drivers/usb/phy/phy-generic.c` | служебный |
| `extcon-mtk-usb` | переключает роль: телефон или хост | `~/extcon/extcon-mtk-usb.c` | да |
| `usb_meta` | заводской режим USB | `~/usb/usb_meta/usb_meta.c` | да |
| `musb_boost` | разгон при передаче по USB | `~/usb/usb_boost/musb_boost_common.c` | да |
| `usb_boost` | то же для USB 3 | `~/usb/usb_boost/usb_boost_common.c` | да |
| `mtu3` | контроллер USB 3, которого здесь нет | `D/drivers/usb/mtu3/mtu3_plat.c` | не нужен |
| `xhci-mtk-hcd-v2` | хост USB 3, которого здесь нет | `~/usb/usb_xhci/xhci-mtk.c` | не нужен |

### Память телефона и карта (10)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `ufs-mediatek-mod` | внутренняя память UFS | `D/drivers/ufs/ufs-mediatek.c` | да |
| `ufs-mediatek-dbg` | журнал UFS | `D/drivers/ufs/ufs-mediatek-dbg.c` | служебный |
| `mtk-mmc` | карта памяти | `D/drivers/mmc/host/mtk-mmc.c` | да |
| `mtk-mmc-dbg` | журнал карты памяти | `D/drivers/mmc/host/mtk-mmc-dbg.c` | служебный |
| `cqhci` | очередь команд MMC | `D/drivers/mmc/host/cqhci-core.c` | служебный |
| `rpmb` | защищённый раздел памяти | `D/drivers/char/rpmb/core.c` | служебный |
| `rpmb-mtk` | то же, часть MediaTek | `D/drivers/char/rpmb/rpmb-mtk.c` | служебный |
| `blocktag` | статистика обращений к накопителю | `~/blocktag/blocktag-core.c` | служебный |
| `zram` | сжатая подкачка в оперативной памяти | `drivers/block/zram/zram_drv.c` | служебный |
| `zsmalloc` | память для zram | `mm/zsmalloc.c` | служебный |

### Питание (14)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mt6397` | главный чип питания MT6359P | `D/drivers/mfd/mt6397-core.c` | да |
| `mt6359p-regulator` | напряжения MT6359P | `D/drivers/regulator/mt6359p-regulator.c` | служебный |
| `mt635x-auxadc` | измерения в MT6359P | `D/drivers/iio/adc/mt635x-auxadc.c` | да |
| `nvmem-mt635x-efuse` | заводские данные MT6359P | `D/drivers/nvmem/mt635x-efuse.c` | да |
| `mtk-pmic-wrap` | линия связи с MT6359P | `D/drivers/soc/mediatek/mtk-pmic-wrap.c` | да |
| `mt6360-core` | основа чипа MT6360 | `D/drivers/mfd/mt6360-core.c` | да |
| `mt6360-regulator` | питание карты памяти, тача и отпечатка | `D/drivers/regulator/mt6360-regulator.c` | служебный |
| `spmi-mtk-pmif` | шина SPMI | `D/drivers/spmi/spmi-mtk-pmif-core.c` | да |
| `mtk-spmi-pmic` | основа чипа MT6315 | `D/drivers/mfd/mtk-spmi-pmic.c` | да |
| `mt6315-regulator` | питание модема от MT6315 | `D/drivers/regulator/mt6315-regulator.c` | да |
| `extdev_io_class` | доступ к внешним чипам, нужен RT5509 | `~/subpmic/extdev_io_class.c` | не нужен |
| `mt63xx-debug` | отладка чипа питания | `D/drivers/mfd/mt63xx-debug.c` | да |
| `mtk-extbuck-debug` | отладка внешних преобразователей | `D/drivers/regulator/mtk-extbuck-debug.c` | да |
| `clkbuf` | тактовый сигнал для радио и NFC | `~/clkbuf/src/clkbuf-ctrl.c` | да |

### Частоты, напряжения, сон (30)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `CPU_DVFS` | частоты процессора | `~/cpufreq_v2/src/mtk_cpufreq_main.c` | да |
| `mtk_ppm_v3` | ограничивает частоты по мощности | `~/ppm_v3/mtk_ppm_main.c` | служебный |
| `Upower` | таблица мощности ядер | `~/upower/mtk_unified_power_api.c` | служебный |
| `mediatek_static_power` | расчёт утечек | `~/leakage_table_v2/mtk_static_power.c` | служебный |
| `mediatek_eem` | подстройка напряжений | `~/eem_v2/plat_k6833/mtk_eem.c` | да |
| `mtk_picachu` | данные для этой подстройки | `~/eem_v2/plat_k6833/mtk_picachu.c` | служебный |
| `mtk_cpuhp` | включение и отключение ядер | `~/cpuhotplug/mtk_cpuhp_core.c` | служебный |
| `mtk_cm_mgr` | связь частоты памяти и процессора | `~/cm_mgr_legacy_v1/mtk_cm_mgr_common.c` | служебный |
| `mtk_cm_mgr_mt6833` | то же для MT6833 | `~/cm_mgr_legacy_v1/mtk_cm_mgr_mt6833.c` | да |
| `mtk-dvfsrc` | частота памяти и напряжение Vcore | `D/drivers/soc/mediatek/mtk-dvfsrc.c` | да |
| `mtk-dvfsrc-helper` | его вспомогательная часть | `~/dvfsrc/dvfsrc-helper.c` | да |
| `mtk-dvfsrc-regulator` | его регулятор | `D/drivers/regulator/mtk-dvfsrc-regulator.c` | да |
| `mtk-dvfsrc-devfreq` | его частоты | `D/drivers/devfreq/mtk-dvfsrc-devfreq.c` | служебный |
| `mtk-dvfsrc-start` | его запуск через прошивку | `D/drivers/soc/mediatek/mtk-dvfsrc-start.c` | служебный |
| `mtk-icc-core` | заявки на скорость памяти | `~/mtk-interconnect/core.c` | служебный |
| `mtk-emi` | то же для контроллера памяти | `D/drivers/interconnect/mediatek/mtk-emi.c` | да |
| `mtk_qos` | приоритеты доступа к памяти | `~/qos/qos-v6833.c` | да |
| `mmqos-common` | скорость памяти для камеры и дисплея | `D/drivers/interconnect/mediatek/mmqos-mtk.c` | служебный |
| `mmqos-mt6833` | то же для MT6833 | `D/drivers/interconnect/mediatek/mmqos-mt6833.c` | да |
| `mtk-mmdvfs` | частоты камеры и дисплея | `D/drivers/soc/mediatek/mtk-mmdvfs.c` | да |
| `mtk-mmdvfs-debug` | их отладка | `~/mmdvfs/mtk-mmdvfs-debug.c` | да |
| `mtk-mmdvfs-ftrace` | их журнал | `~/mmdvfs/mtk-mmdvfs-ftrace.c` | служебный |
| `mtk-mmdebug-vcp-stub` | заглушка для этой отладки | `~/mmdebug/mtk-mmdebug-vcp-stub.c` | служебный |
| `mtk-lpm-legacy` | глубокий сон | `~/lpm_legacy/lpm_module.c` | служебный |
| `mtk-lpm-plat-v1-legacy` | глубокий сон, часть для этого чипа | `~/lpm_legacy/modules/platform/v1/lpm_plat_apmcu.c` | служебный |
| `mtk-lpm-dbg-common-v1-legacy` | журнал сна | `~/lpm_legacy/modules/debug/v1/lpm_dbg_cpuidle_status.c` | да |
| `mtk-lpm-dbg-mt6833-legacy` | журнал сна MT6833 | `~/lpm_legacy/modules/debug/k6833/dbg_init.c` | служебный |
| `mtk_dcm` | снижает такты в простое | `~/dcm/mtk_dcm.c` | служебный |
| `mt6833_dcm` | то же для MT6833 | `~/dcm/mt6833_dcm_internal.c` | служебный |
| `camellia_cpumaxfreq` | файл /proc/cpumaxfreq | `D/drivers/misc/camellia_cpumaxfreq/camellia_cpumaxfreq.c` | служебный |

### Температура и ограничение мощности (10)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `thermal_monitor` | все датчики температуры и ограничители | `~/thermal/v5/mtk_thermal_monitor.c` | да |
| `mtk_pbm` | общий бюджет мощности | `~/pbm/mtk_pbm.c` | да |
| `pmic_lbat_service` | следит за просадкой батареи | `~/power_throttling/pmic_lbat_service.c` | да |
| `mtk_low_battery_throttling` | снижает мощность при низком напряжении | `~/power_throttling/mtk_low_battery_throttling.c` | да |
| `mtk_battery_oc_throttling` | снижает мощность при большом токе | `~/power_throttling/mtk_battery_oc_throttling.c` | да |
| `mtk_bp_thl` | снижает мощность при малом заряде | `~/power_throttling/mtk_bp_thl.c` | да |
| `mtk_dynamic_loading_throttling` | считает доступную мощность батареи | `~/power_throttling/mtk_dynamic_loading_throttling.c` | да |
| `mtk_cpu_power_throttling` | применяет ограничения к процессору | `~/power_throttling/mtk_cpu_power_throttling.c` | да |
| `mtk_md_power_throttling` | применяет ограничения к модему | `~/power_throttling/mtk_md_power_throttling.c` | да |
| `pmic_lvsys_notify` | просадка питания MT6363, которого здесь нет | `~/power_throttling/pmic_lvsys_notify.c` | не нужен |

### Тактирование, выводы, шины (27)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `clk-common` | общий код тактирования | `D/drivers/clk/mediatek/clkdbg.c` | служебный |
| `clk-mt6833` | главные тактовые сигналы | `D/drivers/clk/mediatek/clk-mt6833.c` | да |
| `clk-mt6833-audiosys` | такты звука | `D/drivers/clk/mediatek/clk-mt6833-audiosys.c` | да |
| `clk-mt6833-bus` | такты шин | `D/drivers/clk/mediatek/clk-mt6833-bus.c` | да |
| `clk-mt6833-cam` | такты камеры | `D/drivers/clk/mediatek/clk-mt6833-cam.c` | да |
| `clk-mt6833-i2c` | такты I2C | `D/drivers/clk/mediatek/clk-mt6833-i2c.c` | да |
| `clk-mt6833-img` | такты обработки снимка | `D/drivers/clk/mediatek/clk-mt6833-img.c` | да |
| `clk-mt6833-mfgcfg` | такты видеокарты | `D/drivers/clk/mediatek/clk-mt6833-mfgcfg.c` | да |
| `clk-mt6833-mmsys` | такты дисплея | `D/drivers/clk/mediatek/clk-mt6833-mmsys.c` | да |
| `clk-mt6833-vcodec` | такты видеокодека | `D/drivers/clk/mediatek/clk-mt6833-vcodec.c` | да |
| `clk-fmeter-mt6833` | измеряет частоты | `D/drivers/clk/mediatek/clk-fmeter-mt6833.c` | служебный |
| `fhctl` | плавная смена частоты | `D/drivers/clk/mediatek/clk-fhctl.c` | да |
| `mtk-scpsys` | включает и выключает блоки чипа | `D/drivers/soc/mediatek/mtk-scpsys.c` | служебный |
| `mtk-scpsys-mt6833` | то же для MT6833 | `D/drivers/soc/mediatek/mtk-scpsys-mt6833.c` | да |
| `pinctrl-mt6833` | выводы процессора | `D/drivers/pinctrl/mediatek/pinctrl-mt6833.c` | да |
| `pinctrl-mtk-v2` | общий код выводов и прерываний от них | `D/drivers/pinctrl/mediatek/pinctrl-paris.c` | служебный |
| `pinctrl-mtk-common-v2_debug` | их отладка | `D/drivers/pinctrl/mediatek/pinctrl-mtk-common-v2_debug.c` | служебный |
| `i2c-mt65xx` | шины I2C | `D/drivers/i2c/busses/i2c-mt65xx.c` | да |
| `spi-mt65xx` | шины SPI | `D/drivers/spi/spi-mt65xx.c` | да |
| `spi_slave` | SPI до моста MT6382, которого здесь нет | `~/spi_slave_drv/spi_slave.c` | не нужен |
| `mtk-uart-apdma` | DMA для UART | `D/drivers/dma/mediatek/mtk-uart-apdma.c` | да |
| `mtk-cqdma` | копирование памяти без процессора | `D/drivers/dma/mediatek/mtk-cqdma.c` | да |
| `mt6577_auxadc` | АЦП процессора | `D/drivers/iio/adc/mt6577_auxadc.c` | да |
| `reset-ti-syscon` | сброс блоков, нужен UFS | `D/drivers/reset/reset-ti-syscon.c` | да |
| `nvmem_mtk-devinfo` | заводские данные процессора | `D/drivers/nvmem/mtk-devinfo.c` | да |
| `timer-mediatek` | системный таймер | `D/drivers/clocksource/timer-mediatek.c` | да |
| `rtc-mt6397` | часы | `D/drivers/rtc/rtc-mt6397.c` | да |

### Оперативная память и IOMMU (17)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mtk_iommu` | виртуальные адреса для видео, камеры и дисплея | `D/drivers/iommu/mtk_iommu.c` | да |
| `mtk_iommu_util` | его вспомогательные функции | `~/iommu/mtk-iommu-util.c` | служебный |
| `iommu_debug` | его журнал ошибок | `~/iommu/iommu_debug.c` | да |
| `iommu_gz` | его защищённая часть | `~/iommu/iommu_pseudo.c` | да |
| `iommu_secure` | его защищённые банки | `~/iommu/iommu_secure.c` | да |
| `mtk-smi` | шина между медиаблоками и памятью | `D/drivers/memory/mtk-smi.c` | да |
| `mtk-smi-dbg` | её отладка | `~/smi/mtk-smi-dbg.c` | да |
| `emi` | контроллер памяти | `D/drivers/memory/mediatek/emi_legacy/emi_legacy_v2/emi-cen.c` | да |
| `emi-mpu` | защита областей памяти | `D/drivers/memory/mediatek/emi_legacy/emi_legacy_v2/emi-mpu.c` | да |
| `emi-mpu-v2` | то же для MT6983 | `D/drivers/memory/mediatek/emi_legacy/emi_legacy_v2/emi-mpu-v2.c` | не нужен |
| `emi-mpu-hook-v1` | то же для MT6983 | `D/drivers/memory/mediatek/emi_legacy/emi_legacy_v2/emi-mpu-hook-v1.c` | не нужен |
| `emi-slb` | защита системного кеша, узла нет в dtb | `D/drivers/memory/mediatek/emi_legacy/emi_legacy_v2/emi-slb.c` | не нужен |
| `emi-dummy` | заглушка для модема | `D/drivers/memory/mediatek/emi_legacy/emi-dummy.c` | служебный |
| `mtk_dramc` | тип и частота оперативной памяти | `D/drivers/memory/mediatek/dramc.c` | да |
| `camellia_ion` | старый интерфейс ION для библиотек прошивки | `D/drivers/misc/camellia_ion/camellia_ion.c` | служебный |
| `system_heap` | выделяет общую память приложениям и драйверам | `D/drivers/dma-buf/heaps/mtk_system_heap.c` | служебный |
| `mtk_sec_heap` | выделяет защищённую память | `D/drivers/dma-buf/heaps/mtk_sec_heap.c` | да |

### Защищённая среда (13)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `isee` | TEE Microtrust: ключи, отпечаток | `D/drivers/tee/teei/400/tz_driver/teei_client_main.c` | да |
| `mcDrvModule-ffa` | TEE Trustonic, в прошивке не используется | `D/drivers/tee/gud/600/MobiCoreDriver/main.c` | не нужен |
| `trusted_mem` | память для защищённого видео | `~/trusted_mem/proc.c` | да |
| `gz_main_mod` | гипервизор GenieZone | `~/geniezone/gz_main.c` | да |
| `gz_trusty_mod` | связь с ним | `~/geniezone/gz-trusty/trusty.c` | да |
| `gz_ipc_mod` | сообщения | `~/geniezone/gz-trusty/trusty-ipc.c` | служебный |
| `gz_irq_mod` | прерывания | `~/geniezone/gz-trusty/trusty-irq.c` | да |
| `gz_log_mod` | журнал | `~/geniezone/gz-trusty/gz-log.c` | да |
| `gz_tz_system` | вызов защищённых программ | `~/geniezone/tz_system.c` | да |
| `gz_virtio_mod` | каналы virtio | `~/geniezone/gz-trusty/trusty-virtio.c` | да |
| `gzvm` | виртуальные машины, в dtb выключены | `arch/arm64/geniezone/vm.c` | не нужен |
| `sec-rng` | аппаратные случайные числа | `D/drivers/char/hw_random/sec-rng.c` | да |
| `devmpu` | защита памяти от устройств | `D/drivers/soc/mediatek/devmpu/devmpu.c` | да |

### Сторож, перезагрузка, журналы (19)

| Модуль | Что делает | Исходник | Статус |
|---|---|---|---|
| `mtk_wdt` | сторожевой таймер | `D/drivers/watchdog/mtk_wdt.c` | да |
| `aee_hangdet` | следит, что процессор не завис | `~/aee/hangdet/hangdet.c` | да |
| `monitor_hang` | следит, что система не зависла | `~/monitor_hang/hang_detect.c` | служебный |
| `syscon-reboot-mode` | перезагрузка в recovery и fastboot | `drivers/power/reset/syscon-reboot-mode.c` | да |
| `reboot-mode` | общий код для этого | `drivers/power/reset/reboot-mode.c` | служебный |
| `mrdump` | сохраняет память после падения | `~/aee/mrdump/mrdump_panic.c` | служебный |
| `aee_aed` | отчёты об ошибках | `~/aee/aed/aed-main.c` | служебный |
| `bootprof` | время загрузки | `~/mtprof/bootprof.c` | служебный |
| `irq-dbg` | показывает состояние прерываний | `~/sda/irq-dbg.c` | служебный |
| `irq_monitor` | долгие прерывания | `~/mtprof/irq_monitor_main.c` | служебный |
| `mtk_printk_ctrl` | управление журналом ядра | `~/mtprintk/mtk_printk_ctrl.c` | служебный |
| `mmprofile` | профиль дисплея и камеры | `~/mmp/src/mmprofile.c` | служебный |
| `mme` | журнал дисплея и камеры | `~/mme/src/mmevent.c` | служебный |
| `device-apc-mt6765` | ловит запрещённый доступ к регистрам, MT6833 не поддерживает | `D/drivers/soc/mediatek/devapc/devapc-mt6765.c` | не нужен |
| `mtk_boot_common` | режим загрузки: обычный, recovery, зарядка | `~/boot_common/mtk_boot_common.c` | служебный |
| `arm_dsu_pmu` | счётчики кеша L3 | `drivers/perf/arm_dsu_pmu.c` | да |
| `camellia_stubs` | заглушки функций, нужны камере и вспышке | `D/drivers/misc/camellia_stubs/camellia_stubs.c` | служебный |
| `industrialio-triggered-buffer` | общий код измерений Linux | `drivers/iio/buffer/industrialio-triggered-buffer.c` | служебный |
| `kfifo_buf` | общий код измерений Linux | `drivers/iio/buffer/kfifo_buf.c` | служебный |

## Чего я не знаю

- **Какие чипы стоят у тебя:** подсветка, усилитель динамика, датчик отпечатка, поставщики камер.
- **Что загружает сам Android:** список снят в TWRP. Образ тот же, поэтому эти 272 модуля загружаются и там, но прошивка может добавить что-то ещё.
- **Работают ли на 6.6** камера, Wi-Fi, Bluetooth, звонки, отпечаток и датчики: ты об этом не писал.

## Как узнать точно

Загрузи TWRP на 6.6, подключи USB и открой `adb shell`. Выполни:

```sh
for d in /sys/bus/*/drivers/*; do for n in "$d"/*; do [ -L "$n" ] && [ "${n##*/}" != module ] && echo "${d#/sys/bus/} ${n##*/}"; done; done > /tmp/drivers66.txt
tr ' ' '\n' < /proc/cmdline | grep bklic >> /tmp/drivers66.txt
exit
```

Потом на компьютере:

```sh
adb pull /tmp/drivers66.txt
```

В файле будет видно, какой драйвер подключился к какому устройству. В последней строке `bklic=24` означает подсветку KTD, `bklic=1` означает LM3697.
