/**********************************************************************
** Copyright (C) 2002 David Woodhouse <dwmw2@infradead.org>
**                    Max Reiss <harlekin@handhelds.org> [trivial stuff]
**                    Robert Griebl <sandman@handhelds.org>
**                    Holger Freyther <zecke@handhelds.org> QCOP Interface
**                    Pavel Machek <pavel@ucw.cz>
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
**********************************************************************/

#include <qcopchannel_qws.h>

#include <qpe/qpeapplication.h>
#include <qpe/resource.h>
#include <qpe/ir.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/sound.h>

#include <qpainter.h>
#include <qfile.h>
#include <qtimer.h>
#include <qtextstream.h>
#include <qpopupmenu.h>

#include <unistd.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#include "anyapplet.h"

//===========================================================================

#define VARPATH "/tmp/"

AnyApplet::AnyApplet ( QWidget *parent, const char *name )
		: QWidget ( parent, name )
{
	setFixedHeight ( 18 );
	setFixedWidth ( 14 );

	m_irdaOnPixmap          = Resource::loadPixmap( "irdaapplet/irdaoff" );
	m_irdaOffPixmap         = Resource::loadPixmap( "irdaapplet/irdaon" );
	m_irdaDiscoveryOnPixmap = Resource::loadPixmap( "irdaapplet/magglass" );
	m_receiveActivePixmap   = Resource::loadPixmap( "irdaapplet/receive" );

	m_popup = 0;
	m_wasOn = false;
	m_wasDiscover = false;

        QCopChannel* chan = new QCopChannel("QPE/AnyApplet", this );
        connect(chan, SIGNAL(received(const QCString&,const QByteArray&) ),
                this, SLOT(slotMessage(const QCString&, const QByteArray& ) ) );
}

void AnyApplet::show()
{
	QWidget::show ();
	startTimer (2000);
}

AnyApplet::~AnyApplet()
{
}

void AnyApplet::popup(QString message, QString icon)
{
	if ( !m_popup )
		m_popup = new QPopupMenu ( this );

	m_popup-> clear ();

	if (icon.isEmpty())
		m_popup->insertItem( message, 0 );
	else
		m_popup->insertItem( QIconSet ( Resource::loadPixmap ( icon )), message, 0 );

	QPoint p = mapToGlobal ( QPoint ( 0, 0 ));
	QSize s = m_popup-> sizeHint();
	m_popup-> popup ( QPoint ( p.x() + ( width() / 2 ) - ( s.width() / 2 ),
	                           p.y() - s.height()));

	QTimer::singleShot ( 2000, this, SLOT(popupTimeout()));
}

void AnyApplet::popupTimeout()
{
	m_popup->hide();
}

void AnyApplet::showDiscovered ( )
{
	QFile discovery ( "/proc/net/irda/discovery" );

	if ( discovery. open ( IO_ReadOnly )) {
		bool qcopsend = false;

		QString discoveredDevice;
		QString deviceAddr;

		// since it is /proc we _must_ use QTextStream
		QStringList list =  QStringList::split ( "\n", QTextStream ( &discovery ). read ( ));

		QMap <QString, QString>::Iterator it;

		for ( it = m_devices. begin ( ); it != m_devices. end ( ); ++it )
			it. data ( ). prepend ( "+++" );

		for ( QStringList::Iterator lit = list. begin ( ); lit != list. end ( ); ++lit ) {
			const QString &line = *lit;

			if ( line. startsWith ( "nickname:" )) {
				discoveredDevice = line. mid ( line. find ( ':' ) + 2, line. find ( ',' ) - line. find ( ':' ) - 2 );
				deviceAddr       = line. mid ( line. find ( "daddr:" ) + 9, 8 );

				// qDebug(discoveredDevice + "(" + deviceAddr + ")");

				if ( !m_devices. contains ( deviceAddr )) {
					popup ( tr( "Found:" ) + " " + discoveredDevice );
					//snd_found. play ( );
					qcopsend = true;
				}
				m_devices. replace ( deviceAddr, discoveredDevice );
			}
		}

		for ( it = m_devices. begin ( ); it != m_devices. end ( ); ) {
			// qDebug("AnyMon: delete " + it.currentKey() + "=" + *devicesAvailable[it.currentKey()] + "?");

			if ( it. data ( ). left ( 3 ) == "+++" ) {
				popup ( tr( "Lost:" ) + " " + it. data ( ). mid ( 3 ));
				//snd_lost. play ( );

				QMap <QString, QString>::Iterator tmp = it;
				tmp++;
				m_devices. remove ( it ); // in contrast to QValueListIterator this remove doesn't return the next Iterator
				it = tmp;

				qcopsend = true;
			}
			else
				it++;
		}
		// XXX if( qcopsend ) {
		    QCopEnvelope e ( "QPE/Network", "irdaSend(bool)" );
		    e << ( m_devices. count ( ) > 0 );
		// }
	}
}

void AnyApplet::mousePressEvent ( QMouseEvent * )
{
	QPopupMenu *menu = new QPopupMenu ( this );
	QString cmd;

	/* Refresh active state */
	timerEvent ( 0 );

	if ( !m_devices. isEmpty ( )) {
		menu-> insertItem ( tr( "Discovered Device:" ), 9 );

		for ( QMap<QString, QString>::Iterator it = m_devices. begin ( ); it != m_devices. end ( ); ++it )
			menu-> insertItem ( *it );

		menu-> insertSeparator ( );
	}

	menu-> insertItem ( "First item", 0 );
	menu-> insertItem ( "Second item", 1 );
	menu-> insertItem ( "Third item", 2 );

	QPoint p = mapToGlobal ( QPoint ( 0, 0 ) );
	QSize s = menu-> sizeHint ( );

	p = QPoint ( p. x ( ) + ( width ( ) / 2 ) - ( s. width ( ) / 2 ), p. y ( ) - s. height ( ));

	switch (menu->exec(p)) {
		case 0:
			popup("You selected first menu item");
			timerEvent ( 0 );
			break;
		case 1:
			popup("You selected second menu item");
			timerEvent ( 0 );
			break;
		case 2:
			popup("You selected third one");
			timerEvent( 0 );
			break;
	}

	delete menu;
}

void AnyApplet::timerEvent ( QTimerEvent * )
{
	QFile message(VARPATH "anyapplet.msg");
	if (message.open(IO_ReadOnly)) {
		QString msg = QTextStream(&message).read();
		popup(msg);
		unlink(VARPATH "anyapplet.msg");
	}

	if (1)
		showDiscovered ();

	if (1)
		update ();
}

void AnyApplet::paintEvent ( QPaintEvent * )
{
	QPainter p ( this );

	p. drawPixmap ( 0, 1, m_irdaOnPixmap );

	if (1)
		p. drawPixmap( 0, 1, m_irdaDiscoveryOnPixmap );

	if (1)
		p. drawPixmap( 0, 1, m_receiveActivePixmap );
}

void AnyApplet::slotMessage(const QCString&, const QByteArray&)
{
}
