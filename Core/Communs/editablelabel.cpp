#include "editablelabel.h"

#include <QHBoxLayout>


EditableLabel::EditableLabel(QWidget* parent)
    : QWidget(parent)
{

    m_label = new QLabel(this);

    m_editor = new QLineEdit(this);
    m_editor->hide();


    QHBoxLayout* layout = new QHBoxLayout(this);

    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);


    layout->addWidget(m_label);
    layout->addWidget(m_editor);



    connect(m_editor,
            &QLineEdit::editingFinished,
            this,
            &EditableLabel::finishEditing);
}



//--------------------------------------------------
// Texte
//--------------------------------------------------

void EditableLabel::setText(const QString& text)
{
    m_label->setText(text);
    m_editor->setText(text);
}


QString EditableLabel::text() const
{
    return m_label->text();
}



//--------------------------------------------------
// Placeholder
//--------------------------------------------------

void EditableLabel::setPlaceholderText(const QString& text)
{
    m_editor->setPlaceholderText(text);
}



//--------------------------------------------------
// Edition
//--------------------------------------------------

void EditableLabel::setEditable(bool editable)
{
    m_editable = editable;
}


bool EditableLabel::isEditable() const
{
    return m_editable;
}



//--------------------------------------------------
// Accès widgets internes
//--------------------------------------------------

QLabel* EditableLabel::label() const
{
    return m_label;
}


QLineEdit* EditableLabel::editor() const
{
    return m_editor;
}



//--------------------------------------------------
// Gestion clic
//--------------------------------------------------

void EditableLabel::mousePressEvent(QMouseEvent* event)
{
    if(m_editable &&
        event->button() == Qt::LeftButton)
    {
        startEditing();
    }


    QWidget::mousePressEvent(event);
}



//--------------------------------------------------
// Début édition
//--------------------------------------------------

void EditableLabel::startEditing()
{
    m_label->hide();


    m_editor->setText(
        m_label->text()
        );


    m_editor->show();

    m_editor->setFocus();
    m_editor->selectAll();
}



//--------------------------------------------------
// Fin édition
//--------------------------------------------------

void EditableLabel::finishEditing()
{
    QString value = m_editor->text();

    if(value == m_label->text()) return;

    m_label->setText(value);

    m_editor->hide();
    m_label->show();


    emit textEdited(value);
}
