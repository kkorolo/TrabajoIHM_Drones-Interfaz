import sys
s=open(sys.argv[1]).read()
s=s.replace('            e->pasarTiempo(0.1);','            e->pasarTiempo(0.1); segundosGuion += 0.1;',1)
s=s.replace('class Programa','static double segundosGuion = 0;\nclass Programa',1) if 'class Programa' in s else s.replace('struct Programa','static double segundosGuion = 0;\nstruct Programa',1)
s=s.replace('carpeta.path() + "/salida", dron','qEnvironmentVariable("SALIDA", carpeta.path() + "/salida"), dron')
s=s.replace('#include <QTemporaryDir>\n','#include <QTemporaryDir>\n#include <QDirIterator>\n',1)
s=s.replace('// Ejecuta un guion de texto, una orden','''static void txt(QQuickItem *raiz, QStringList &l)
{
    if (!raiz || !raiz->isVisible() || raiz->opacity() == 0) return;
    const QString t = raiz->property("text").toString();
    if (!t.isEmpty()) l << QString("%1 [%2] (%3,%4 %5x%6)").arg(t.left(200), Programa::nombreDe(raiz)).arg(int(raiz->mapToScene({0,0}).x())).arg(int(raiz->mapToScene({0,0}).y())).arg(int(raiz->width())).arg(int(raiz->height()));
    for (QQuickItem *h : raiz->childItems()) txt(h, l);
}
// Ejecuta un guion de texto, una orden''',1)
s=s.replace('''    Programa p;
    int fallos = 0;
''','''    Visor visor;
    QDesktopServices::setUrlHandler("file", &visor, "abrir");
    Programa p;
    int fallos = 0;
    const auto sitio = [&p](const QString &n) { QQuickItem *i = p.buscar(n); return i ? i : Programa::porTexto(p.ventana->contentItem(), n); };
    const auto centro = [](QQuickItem *i) { return i->mapToScene({i->width() / 2, i->height() / 2}).toPoint(); };
''',1)
s=s.replace('''        } else if (orden == "nombres") {''','''        } else if (orden == "eco") qInfo("ECO %s", qPrintable(resto));
        else if (orden == "sql") {
            for (const QVariantMap &f : p.e->db.filas(resto)) {
                QStringList l; for (auto it = f.begin(); it != f.end(); ++it) l << it.key() + "=" + it.value().toString();
                qInfo("SQL | %s", qPrintable(l.join(" | ")));
            }
        } else if (orden == "exec") { bien = p.e->db.ejecutar(resto); p.e->db.avisar(); }
        else if (orden == "textos") { QStringList l; txt(uno.isEmpty() ? p.ventana->contentItem() : p.buscar(uno), l); qInfo("TEXTOS:\\n  %s", qPrintable(l.join("\\n  "))); }
        else if (orden == "foto") {
            QObject *pagina = p.buscar("pantalla")->property("item").value<QObject *>();
            bien = QMetaObject::invokeMethod(pagina, "ponerFoto", Q_ARG(QVariant, QVariant(QUrl::fromLocalFile(resto))));
        } else if (orden == "fotonueva") qInfo("fotonueva -> %d", p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(resto)));
        else if (orden == "carpeta") qInfo("carpeta -> %d", p.e->informes.elegirCarpeta(QUrl::fromLocalFile(resto)));
        else if (orden == "importar") qInfo("importar -> %d", p.e->planificador.importar(QUrl::fromLocalFile(resto)));
        else if (orden == "pagina") qInfo("PAGINA = %s", qPrintable(p.e->navegacion.pagina()));
        else if (orden == "puntos") p.ponerPuntos(uno.toInt(), dos.isEmpty() ? 40 : dos.toDouble());
        else if (orden == "rotulos") qInfo("ROTULOS %s: %s", qPrintable(resto), qPrintable(p.rotulosMal(resto).join("; ")));
        else if (orden == "tapados") qInfo("TAPADOS %s: %s", qPrintable(uno), qPrintable(p.tapados(uno, dos.split(' ')).join("; ")));
        else if (orden == "motivo") qInfo("MOTIVO %s: %s", qPrintable(resto), qPrintable(p.motivo(resto)));
        else if (orden == "aviso") qInfo("AVISO: %s", qPrintable(p.avisoLeido()));
        else if (orden == "teclear") p.teclear(resto);
        else if (orden == "como") p.entrar(resto.section(' ', 0, 0), resto.section(' ', 1, 1), resto.section(' ', 2));
        else if (orden == "activo") { QQuickItem *i = p.buscar(resto); qInfo("ACTIVO %s = %s", qPrintable(resto), i ? qPrintable(i->property("activo").toString()) : "no se ve"); }
        else if (orden == "rect") { QQuickItem *i = p.buscar(resto); if (!i) qInfo("RECT %s = no se ve", qPrintable(resto)); else { const QRectF r = Programa::enVentana(i); qInfo("RECT %s = %.0f,%.0f %.0fx%.0f", qPrintable(resto), r.x(), r.y(), r.width(), r.height()); } }
        else if (orden == "doble") { QQuickItem *i = sitio(resto); bien = i; if (i) { QTest::mouseDClick(p.ventana, Qt::LeftButton, {}, centro(i)); QTest::qWait(30); } }
        else if (orden == "dosclics") { QQuickItem *i = sitio(resto); bien = i; if (i) { const QPoint c = centro(i); QTest::mouseClick(p.ventana, Qt::LeftButton, {}, c); QTest::qWait(60); p.pasar(0.1); QTest::mouseClick(p.ventana, Qt::LeftButton, {}, c); QTest::qWait(30); } }
        else if (orden == "clic") { QTest::mouseClick(p.ventana, Qt::LeftButton, {}, punto(resto)); QTest::qWait(20); }
        else if (orden == "alactivarse") {      // clic en el deshabilitado cada 0,4 s hasta que se activa: nunca debe mandar
            bien = false;
            for (int k = 0; k < 200 && !bien; ++k) {
                QQuickItem *i = p.buscar(resto); if (!i) break;
                bien = i->property("activo").toBool();
                QTest::mouseClick(p.ventana, Qt::LeftButton, {}, centro(i)); QTest::qWait(5);
                if (!bien) p.pasar(0.4);
            }
            qInfo("ALACTIVARSE %s: activo=%d orden=«%s»", qPrintable(resto), bien, qPrintable(p.e->vuelo.ordenEnviada()));
        }
        else if (orden == "hastaactivo") bien = p.hasta([&] { return p.buscar(resto) && p.activo(resto); }, 60);
        else if (orden == "hastaver") bien = p.hasta([&] { return sitio(resto) != nullptr; }, 600);
        else if (orden == "reloj") qInfo("RELOJ %.0f s %s", segundosGuion, qPrintable(resto));
        else if (orden == "hastaleer") { bien = false; for (int k = 0; k < 600 && !bien; ++k) { QTest::qWait(50); p.pasar(0.05); bien = sitio(resto) != nullptr; } }
        else if (orden == "abiertos") { for (const QUrl &u : std::as_const(visor.abiertos)) qInfo("ABIERTO %s existe=%d", qPrintable(u.toLocalFile()), QFile::exists(u.toLocalFile())); qInfo("ABIERTOS %d", int(visor.abiertos.size())); }
        else if (orden == "ls") { QDirIterator it(qEnvironmentVariable("SALIDA", p.carpeta.path() + "/salida"), QDir::Files, QDirIterator::Subdirectories); while (it.hasNext()) qInfo("SALIDA %s", qPrintable(it.next())); }
        else if (orden == "ack") bien = p.buscar("reconocer") ? p.pulsar("reconocer") : p.pulsar("reconocerBanda");
        else if (orden == "ver") {
            QStringList l;
            for (const char *n : {"bandaPrioridad", "bandaTexto", "bandaReconocida", "bandaVacia", "cabeceraAsistente", "tituloAsistente", "accionAsistente", "ordenVuelo", "estadoVuelo", "valor_modo", "valor_bateria", "textoAviso"}) {
                QQuickItem *i = p.buscar(n); const QString t = i ? i->property("text").toString() : QString();
                if (!t.isEmpty()) l << t;
            }
            qInfo("VER %s | %s", qPrintable(resto), qPrintable(l.join(" | ").replace('\\n', ' ')));
        } else if (orden == "ordenes") {
            for (const QVariantMap &f : p.e->db.filas("SELECT accion FROM eventos WHERE tipo='Orden' ORDER BY id")) qInfo("ORDEN %s", qPrintable(f["accion"].toString()));
        } else if (orden == "nombres") {''',1)
s=s.replace('tst_interfaz.moc','tst_r6.moc')
open(sys.argv[2],'w').write(s)
