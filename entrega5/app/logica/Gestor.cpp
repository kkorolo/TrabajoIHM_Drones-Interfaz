#include "Gestor.h"

#include "Formato.h"

Gestor::Gestor(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent)
    : QObject(parent), m_db(db), m_sesion(sesion), m_registro(registro)
{
}

void Gestor::borrarError()
{
    if (m_error.isEmpty())
        return;
    m_error.clear();
    m_campoError.clear();
    emit errorCambiado();
}

bool Gestor::fallo(const QString &mensaje, const QString &campo)
{
    m_error = mensaje;
    m_campoError = campo;
    emit errorCambiado();
    return false;
}

bool Gestor::permitido(Permiso permiso)
{
    if (m_sesion.puede(permiso)) {
        borrarError();
        return true;
    }
    m_registro.anotar("Sesión", "Media",
                      permiso == Permiso::Pilotar ? "Orden de piloto sin permiso" : "Orden de inspección sin permiso",
                      "Rechazada");
    return fallo("Su rol no permite hacer esto.");
}

bool Gestor::comprobarFecha(const QString &texto, QDate &fecha)
{
    fecha = Formato::leerFecha(texto);
    const QString mal = Formato::errorFecha(texto);
    return mal.isEmpty() ? true : fallo(mal, "fecha");
}
