# LOG — події й рішення

## 2026-11-27
- Обрали тему **B: наземна станція для дрона-інспектора** (Qt Quick + C++).
- Кирило працює над усіма чотирма частинами: планування місії, політ і телеметрія, тривоги й аварії, перегляд інспекції.
- Правила роботи:
  - документи для курсу пишемо іспанською, нотатки й спілкування українською;
  - хід роботи фіксуємо в LOG.md (події й рішення), UROKY.md (уроки), BACKLOG.md (відкриті задачі);
  - наприкінці кожної сесії оновлюємо ці три файли.
- Дати здач ще невідомі (у PDF «Pendiente»).
- Уточнення: група з 4 осіб є, Кирило бере участь у всіх чотирьох частинах (а не робить проєкт сам).
- Кирило координує здачу 1 (специфікація вимог).
- Створено `entrevistas_tabla.md`: 4 однакові відкриті питання для обох персон (Kyrylo пілот, Elena інспекторка) з відповідями. Додане поза профілями позначено [Añadido]. Відповіді треба перевірити на реальних людях перед здачею.
- Persona 1 переписана під реальний контекст: Kyrylo пілот Xtra2 UPV (Generación Espontánea), 2 роки в XtraChallenge (вантажні дрони з фіксованим крилом). Прибрано лінії електропередач, фургон, «Piloto Jefe», 40 waypoints; сумнівне позначено [Por confirmar]. Оновлено entrevistas_tabla.md і .docx.
- Кирило підтвердив (він сам і є пілотом-респондентом): аварійна посадка через батарею була рік тому; літає вручну з пульта; у полі є ноутбук з телеметрією. Таблицю оновлено, лишились [Por confirmar] у питаннях 2 і 4.
- Заповнено П.2 і П.4 пілота: найдовше займає збирання й налаштування літака та налаштування місії (геозона); телеметрія губиться у файлах, потрібне зберігання в БД. [Por confirmar] у відповідях пілота більше немає.
- Виправлення: налаштування місії й геозони Кирило насправді не робить, це уявне використання. У П.2 переписано як «Expectativa, no práctica actual», з фрустрацій прибрано, у цілях лишилось як очікування.
- Кирило надіслав фінальну версію розділу 1 (інтерв'ю й персони). Збережено дослівно в `entrevistas_final.md` (таблицю оформлено як Markdown, текст без змін).
- Оновлено відповідь пілота на П.3 у `entrevistas_final.md`: тривога спрацювала надто пізно, батареї не вистачало на повернення.
- Розділ 3 (вимоги) оформлено за Volere: `entrega1/requisitos_volere.md` і `.docx` (картки snow card, реальні таблиці Word). 14 RF → 25 атомарних RF, 7 RNF → 12 RNF. Додано [Añadido]: RF-12 режими manual/automático (вимога завдання, якої не було), RF-25 GeoJSON, RNF-11 навчання, RNF-12 мова й одиниці; розділ 3.4 «Aspectos abiertos». Неперевірні критерії переписано (normativa → ліміт 120 м, CPU 35 % прибрано, 10 Hz прибрано). Рев'ю українською: `entrega1/revision_requisitos.md`. Satisfacción/insatisfacción = оцінка команди, треба підтвердити в клієнта.
- Кирило: картки Volere — забагато. Повернулися до його таблиці (компактний формат): виправлено критерії й суперечності, додано колонки ID і Fuente, RF-15 режими manual/auto, RNF поділено на обмеження (Volere 4) і закон (Volere 17). 15 RF + 8 RNF, 3 сторінки. Версію з картками перенесено в `entrega1/version_fichas/`.
- Розділ 3: усі «;» замінено на крапки (26 місць), за проханням Кирила, щоб текст читався природніше.
- Розділ 3: колонку Fuente прибрано за проханням Кирила (джерела лишились у _gen/simple.py).

## 2026-12-01
- E1 enviada; PDF final en entrega1/final/.
- Empezamos E2 (Escenarios y tareas). Kyrylo trae borrador con 3 escenarios. Faltan: 4º escenario, HTA y tabla de errores.

- 2026-12-03: Зроблено гайд іспанською для колег по Entrega 3 (Diseño conceptual), 6 стор.: entrega3/guia/Guia_Entrega3_DisenoConceptual.pdf (+ .md джерело). Приклади позначені як чернетки. Відкриті питання: один чи два головні контейнери, рубрика Entrega 3, що робить дрон при втраті зв'язку.

## 2026-12-09 — E3, objetos de tarea
- Перевірено `entrega3/objetos_tarea.docx` проти E1 (фінальний PDF), E2 (casos de uso concretos C1–C4, R01–R12), Tema 5 і гайду E3. Виправлено docx і md (тепер генеруються з `entrega3/_gen/objetos.py`). Оригінал збережено в `entrega3/_old/`.
- Основні зміни: Hallazgo (foto) розділено на Foto і Hallazgo. Додано Ruta, Waypoint, Geovalla (частина 1 «Planificación» не мала об'єктів). Позначено objetos hijo. Модо дрона = manual / automático, стани польоту перенесено в estado de Misión. «Aterrizar aquí» → Punto de aterrizaje, додано «Aterrizar ya». Альтитуда й румб дрона: origen D, не C2. Alarma: + causa, + pasos sugeridos, «decisión tomada» → Evento. Registro de eventos → Evento. Revocar a las 72 h прибрано з дій (це робить система, йде в asignación de funciones). Додано рядок про acciones críticas.
- Чужу Tabla 1 (16 об'єктів) не редагували, лише дали думку Кирилові.
- Кирило: не змішувати з чужою таблицею, waypoint = атрибут. Прибрано об'єкти Ruta, Waypoint, Geovalla. У Misión повернуто «Ruta con waypoints» (C1), geovallas стали атрибутом Misión (D). До Cámara додано «Grabar vídeo» з його останньої версії. 12 об'єктів. Чекаємо ще одну таблицю від Кирила.
- Кирило уточнив: потрібні всі об'єкти за теорією, з підоб'єктами (Misión → Ruta → Waypoint). Повернуто Ruta, Waypoint, Geovalla як objetos hijo з позначкою «en X» (батько). Додано Mapa offline (RF-05) і yaw камери (E2 2.6). Перевірено покриття: усі 14 RF фінального E1, 8 даних і 5 збоїв симулятора мають свій об'єкт або атрибут. 16 об'єктів, 3 сторінки.
- Фактчекінг таблиці об'єктів: колонку Origen переписано точними кодами (C1–C4, E1-n, E1-RNFn, E2-2.x, Rnn, Sim, Enun, Dominio). Кожна дія має своє джерело в дужках (прибрано незрозуміле «(D)»). Додано Usuario: contraseña і Registrarse (E2-2.1). Dron: identificador (E1-3), dato obsoleto (R09). Informe: mapa, JSON. «Registro de eventos» → «Evento de seguridad» (E2-2.3, E1-12). Revocar прибрано (робить система). Цитати по кожному коду: entrega3/fuentes_objetos.md.
- Кирило: коди E1-n/Sim/Enun/Dominio в Word — не треба. Повернуто простий Origen (лише C1–C4 і D), з дій прибрано всі дужки з джерелами. Цитати лишились тільки в нотатці entrega3/fuentes_objetos.md для Кирила.
- Alarma: додано типи altitud і desviación de la ruta (з E2-2.3), за рішенням Кирила.
- Misión: додано «Dron asignado» (історія польотів за дроном = список місій) і «Telemetría registrada» (траса для аналізу після польоту), обидва D. Погоджено з Кирилом.
- Кирило погодив фінальну таблицю об'єктів (16 об'єктів) і вставляє її у фінальний документ E3.
- Кінець сесії 2026-12-09: таблицю об'єктів Кирило вставив у фінальний документ E3. Уроки записано в UROKY.md.

## 2026-12-15
- E3 здано. Старт E4 (Prototipos) у Claude Code. Створено CONTEXTO_PROYECTO.md (контекст для Claude Code) і entrega4/MASTER_PROMPT_ClaudeCode.md. Кирило дасть Claude Code 10 PDF практичних для рівня Qt.
- Налаштовано Git: remote origin = kkorolo/TrabajoIHM_Drones-Interfaz, доступ є. Перший pull/push робить Claude Code. Далі E4 ведемо в Claude Code локально.
- Claude Code, налаштування: `git pull --allow-unrelated-histories`, `.gitignore` (build*/, *.user, .DS_Store, docs/teoria/), перший коміт і push. Figma MCP працює (фрейм `mainScreen` 1920x1080, порожній). Посилання на Figma low-fi додано в CLAUDE.md.
- Крок 0 E4: прочитано завдання, E1–E3, Tema6–8, практичні S1–S9 (PDF + код). Рівень Qt описано Кирилу. Чекаємо відповіді на уточнювальні питання перед кроком 1.
