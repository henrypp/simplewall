<h1 align="center">simplewall</h1>

<p align="center">
	<a href="https://github.com/henrypp/simplewall/releases"><img src="https://img.shields.io/github/v/release/henrypp/simplewall?style=flat-square&include_prereleases&label=version" /></a>
	<a href="https://github.com/henrypp/simplewall/releases"><img src="https://img.shields.io/github/downloads/henrypp/simplewall/total.svg?style=flat-square" /></a>
	<a href="https://github.com/henrypp/simplewall/issues"><img src="https://img.shields.io/github/issues-raw/henrypp/simplewall.svg?style=flat-square&label=issues" /></a>
	<a href="https://github.com/henrypp/simplewall/graphs/contributors"><img src="https://img.shields.io/github/contributors/henrypp/simplewall?style=flat-square" /></a>
	<a href="https://github.com/henrypp/simplewall/blob/master/LICENSE"><img src="https://img.shields.io/github/license/henrypp/simplewall?style=flat-square" /></a>
</p>

<p align="center">
	<a href="./README.md">English</a> ·
	<a href="#описание">Описание</a> ·
	<a href="#системные-требования">Системные требования</a> ·
	<a href="#возможности">Возможности</a> ·
	<a href="#faq">FAQ</a>
</p>

-------

<p align="center">
	<i style="color: red">Определённо для опытных пользователей!</i>
</p>

-------

<p align="center">
	<img src="/images/simplewall.png" />
</p>

### Описание:
Простой инструмент для настройки [Windows Filtering Platform (WFP)](https://docs.microsoft.com/en-us/windows/win32/fwp/windows-filtering-platform-start-page) который контролирует сетевую активность.

Это лёгкое приложение весит меньше мегабайта, и совместимо с Windows 7 SP1 и выше операционными системами.
Вы можете на выбор загрузить установочную или портативную версию приложения. Для корректной работы **ТРЕБУЮТСЯ** права администратора.

```
Для активации портативного режима, создайте "simplewall.ini" в папке программы, или переместите его из "%APPDATA%\Henry++\simplewall".
```

### Обратите внимание:
Имейте ввиду, simplewall это не приложение управления Windows Firewall, и никоим образом не взаимодействует с Windows Firewall. Он работает через [Windows Filtering Platform (WFP)](https://docs.microsoft.com/en-us/windows/win32/fwp/windows-filtering-platform-start-page) который работает через внутреннее API и системные сервисы которые дают возможность создавать такие приложения. [Windows Filtering Platform (WFP)](https://docs.microsoft.com/en-us/windows/win32/fwp/windows-filtering-platform-start-page) это технология разработки, а не фаервол в целом, а simplewall это приложение которое использует данную технологию.

### Идиотские обзоры:
[<img src="/images/idiot_n1.png" />](https://alternativeto.net/software/simplewall-firewall/about/)

Смотрим на этого, он даже не знает про [.gitmodules](https://github.com/henrypp/simplewall/blob/master/.gitmodules) и как его использовать, лол.

PS: Без лоха - жизнь плоха, лол!

### Системные требования:
- Windows 7, 8, 8.1, 10, 11 (64-bit/ARM64)
- Процессор с поддержкой SSE2
- <s>KB2533623</s> [KB3063858](https://www.microsoft.com/en-us/download/details.aspx?id=47442) обновление обязательно для Windows 7

### Возможности:
- Простой интерфейс без навязчивых всплывающих окон
- [Редактор правил](https://github.com/henrypp/simplewall#редактор-правил) (для создания собственных правил)
- [Список блокировки](https://crazymax.dev/WindowsSpyBlocker/blocking-rules/simplewall/) (блокирование шпионских адресов и телеметрии Windows)
- Лог сброшенных пакетов с уведомлением и записью в файл (win7+)
- Поддержка Windows Subsystem for Linux (WSL) (win10+)
- Информация о разрешённых пакетах (win8+)
- Поддержка Windows Store (win8+)
- Поддержка сервисов Windows
- Свободный и с открытым исходным кодом
- Поддержка локализации
- Поддержка IPv6

### Пожертвования:
- [Bitcoin](https://www.blockchain.com/btc/address/1LrRTXPsvHcQWCNZotA9RcwjsGcRghG96c) (BTC)
- [Ethereum](https://www.blockchain.com/explorer/addresses/eth/0xe2C84A62eb2a4EF154b19bec0c1c106734B95960) (ETH)
- [Yandex Money](https://yoomoney.ru/to/4100115776040583) (RUB)
- [Paypal](https://paypal.me/henrypp) (USD)

### GPG сигнатура:
В папке программы у исполняемых файлов есть GPG сигнатура `simplewall.exe.sig`.

- Public key: [pubkey.asc](https://raw.githubusercontent.com/henrypp/builder/master/pubkey.asc) ([pgpkeys.eu](https://pgpkeys.eu/pks/lookup?op=index&fingerprint=on&search=0x5635B5FD))
- Key ID: 0x5635B5FD
- Fingerprint: D985 2361 1524 AB29 BE73 30AC 2881 20A7 5635 B5FD

### Установка:
При установке правил можно выбрать 2 режима работы:
- Постоянные правила - правила будут работать пока вы не отключите их вручную.
- Временные правила - правила удалятся при перезагрузке.

### Удаление:
При удалении simplewall, все установленные фильтры остаются в системе.
Для удаления фильтров simplewall, нажмите кнопку "Удалить фильтры" в главном окне.

### Коммандная строка:

~~~
-install - включить фильтрацию.
-install -temp - включить временную фильтрацию (до перезагрузки).
-install -silent - включить фильтрацию без подтверждения.
-uninstall - удалить фильтры (только с подтверждением).
~~~

### Редактор правил:
simplewall имеет 2 типа правил:
- **Глобальные правила:** правило применяется для всех приложений.
- **Специальные правила:** правило применяется только для указанных приложений.

<img src="/images/simplewall_rules.png" />

### Синтаксис правил:

Для задания приложения для правила, откройте правило и перейдите на вкладку "Приложения".

<details>
<summary>Синтаксис правил:</summary>

---
- IP адреса `192.168.0.1; 192.168.0.1; [fc00::]`
- IP адреса с портом `192.168.0.1:80; 192.168.0.1:443; [fc00::]:443;`
- Диапазоны IP `192.168.0.1-192.168.0.255; 192.168.0.1-192.168.0.255;`
- Диапазоны IP с портом `192.168.0.1-192.168.0.255:80; 192.168.0.1-192.168.0.255:443;` (v2.0.20+)
- IP-адреса с длиной префикса (CIDR) `192.168.0.0/16; 192.168.0.0/24; fe80::/10`
- Порты `21; 80; 443;`
- Диапазоны портов `20-21; 49152-65534;`

_PS: Чтобы указать несколько IP-адресов и/или портов, разделяйте их с точкой с запятой `;`._

---
</details>

<details>
<summary>IPv4 с длиной префикса (CIDR):</summary>

---
| Address format | Mask |
| -------- | ------- |
| a.b.c.d/32 | 255.255.255.255 |
| a.b.c.d/31 | 255.255.255.254 |
| a.b.c.d/30 | 255.255.255.252 |
| a.b.c.d/29 | 255.255.255.248 |
| a.b.c.d/28 | 255.255.255.240 |
| a.b.c.d/27 | 255.255.255.224 |
| a.b.c.d/26 | 255.255.255.192 |
| a.b.c.d/25 | 255.255.255.128 |
| a.b.c.0/24 | 255.255.255.0|
| a.b.c.0/23 | 255.255.254.0|
| a.b.c.0/22 | 255.255.252.0|
| a.b.c.0/21 | 255.255.248.0|
| a.b.c.0/20 | 255.255.240.0|
| a.b.c.0/19 | 255.255.224.0|
| a.b.c.0/18 | 255.255.192.0|
| a.b.c.0/17 | 255.255.128.0|
| a.b.0.0/16 | 255.255.0.0|
| a.b.0.0/15 | 255.254.0.0|
| a.b.0.0/14 | 255.252.0.0|
| a.b.0.0/13 | 255.248.0.0|
| a.b.0.0/12 | 255.240.0.0|
| a.b.0.0/11 | 255.224.0.0|
| a.b.0.0/10 | 255.192.0.0|
| a.b.0.0/9 | 255.128.0.0|
| a.0.0.0/8 | 255.0.0.0|
| a.0.0.0/7 | 254.0.0.0|
| a.0.0.0/6 | 252.0.0.0|
| a.0.0.0/5 | 248.0.0.0|
| a.0.0.0/4 | 240.0.0.0|
| a.0.0.0/3 | 224.0.0.0|
| a.0.0.0/2 | 192.0.0.0|
| a.0.0.0/1 | 128.0.0.0|
| 0.0.0.0/0 | 0.0.0.0|
---
</details>

<details>
<summary>IPv6 с длиной префикса (CIDR):</summary>

---
[IPv6 CIDR blocks](https://www.mediawiki.org/wiki/Help:Range_blocks/IPv6)
---
</details>

### FAQ:
#### Q: Интернет заблокирован пока simplewall не запущен?
A: Да. Установленные фильтры продолжают свою работу даже если simplewall не запущен.

#### Q: Какие приложения блокируются в настройке по умолчанию?
A: По умолчанию, simplewall блокирует **ВСЕ** приложения. Вам нет необходимости задавать какие-то правила для блокирования определённых приложений.

#### Q: Безопасно ли использовать simplewall вместе с Windows Firewall?
A: Да. Нет необходимости отключать Windows Firewall. Эти два фаервола работают независимо друг от друга.

#### Q: Как отключить [список блокировки](https://crazymax.dev/WindowsSpyBlocker/blocking-rules/simplewall/) полностью?
A: Отрыть `Настройки` -> `Список блокировки` и установить переключатель в каждой группе на `Отключить`.

#### Q: Где режим чёрного списка?
A: Чёрный список удалён много лет тому назад за бесполезностью. Но если он вам, по какой-то причине необходим, то настроить его несложно:

<details>
<summary>Решение: Настроить режим чёрного списка в simplewall:</summary>

---
1) Открыть `Настройки` -> `Правила`
2) Снять галочку с параметров `Блокировать исходящие соединения` и `Блокировать входящие соединения`.
3) Создайте правило (зелёный крестик на панели инструментов) с действием `Заблокировать`, задать `Направление` на `Любое`, задать имя как `Block connection` и оставить `Local` и `Remote` адреса пустыми.
4) Теперь можно применять новое правило к любому приложению по правом клику чтобы запретить ему доступ в сеть.
---
</details>

#### Q: Почему моя сеть имеет восклицательный знак?
A: Когда вы подключаетесь к сети Windows проверяет сетевое соединение используя Active Probing. Эта возможность имеет название NCSI (Network Connectivity Status Indicator). Вы можете решить это волпользовавшись следующими путями:

<details>
<summary>Решение 1: Включить встроенное правило NCSI:</summary>

---
1) Отркрыть вкладку `Системные правила`.
2) Включить правило `NCSI` (включено по умолчанию).
---
</details>

<details>
<summary>Решение 2: Отключить NCSI через системный реестр:</summary>

---
Создайте `Disable NCSI.reg` запишите следующее и импортируйте в реестр.

```reg
Windows Registry Editor Version 5.00

[HKEY_LOCAL_MACHINE\SOFTWARE\Policies\Microsoft\Windows\NetworkConnectivityStatusIndicator]
"NoActiveProbe"=dword:00000001
"DisablePassivePolling"=dword:00000001
```
---
</details>

<details>
<summary>Решение 3: Отключить NCSI через групповые политики:</summary>

---
1) Откройте редактор групповых политик `gpedit.msc`.
2) Перейдите в `Конфигурация компьютера -> Административные шаблоны -> Система -> Internet Communication Management -> Internet Communication Settings`.
3) Дважды нажмите на `Turn off Windows Network Connectivity Status Indicator active tests` и выберите `Включить`. Затем `OK`.
4) Откройте `Терминал (Админ)` и введите `gpupdate /force` для незамедлительного принятия измения сделаного вами в редакторе групповых политик (п.1).
---
</details>

#### Q: Как отключить Windows Firewall?
Откройте `Терминал (Админ)`, и введите следующие комманды.

<details>
<summary>Отключить все профили Windows Firewall:</summary>

---
~~~bat
netsh advfirewall set allprofiles state off
~~~
---
</details>

<details>
<summary>Включить все профили Windows Firewall:</summary>

---
~~~bat
netsh advfirewall set allprofiles state on
~~~
---
</details>

#### Q: Как раздобыть всю информацию об установленных фильтрах?
Откройте `Терминал (Админ)`, и введите следующие комманды.

<details>
<summary>Сохранить информацию о фильтрах в файл <code>filters.xml</code>:</summary>

---
~~~bat
cd /d %USERPROFILE%\Desktop

netsh wfp show filters
~~~
---
</details>

<details>
<summary>Сохранить информацию о providers, callouts и layers в файл <code>wfpstate.xml</code>:</summary>

---
~~~bat
cd /d %USERPROFILE%\Desktop

netsh wfp show state
~~~
---
</details>

Открывай в текстовом редакторе и изучай!

#### Q: Как разрешить доступ к Windows Update?
<details>
<summary>Windows 10 и выше:</summary>

---
Открыть `Настройки` -> `Правила` -> `Разрешить Windows Update`.
<br />
Это работающий метод описанный [здесь](https://github.com/henrypp/simplewall/issues/677).

---
</details>

<details>
<summary>Windows 8.1 и ниже:</summary>

---
Перейдите на вкладку `Системные правила` и включите правило `Windows Update service`.

---
</details>

#### Q: Другие вопросы:
- [Интеграция в центр Windows Security (невозможно)](https://stackoverflow.com/questions/3698285/how-can-i-tell-the-windows-security-center-that-im-an-antivirus/3698375#3698375)

<details>
<summary>Список недокументированных настроек:</summary>

---
~~~ini
IsSaveAppsWithEnvironment=TRUE # 3.9+
IsNetworkMonitorEnabled=TRUE
IsInternalRulesDisabled=FALSE
IsBackupProfile=TRUE
BackupPeriod=BACKUP_HOURS_PERIOD
BackupTimestamp=0
IsOCSPEnabled=FALSE
UseStealthMode=TRUE
~~~
</details>

---
- Сайт: [github.com/henrypp](https://github.com/henrypp)
- Поддержка: sforce5@mail.ru
---
(c) 2016-2027 Henry++
