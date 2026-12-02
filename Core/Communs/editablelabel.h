#ifndef EDITABLELABEL_H
#define EDITABLELABEL_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QMouseEvent>


class EditableLabel : public QWidget
{
    Q_OBJECT

public:

    explicit EditableLabel(QWidget* parent = nullptr);


    // Texte affiché
    void setText(const QString& text);
    QString text() const;


    // Placeholder édition
    void setPlaceholderText(const QString& text);


    // Activation édition
    void setEditable(bool editable);
    bool isEditable() const;


    // Accès pour le système de style
    QLabel* label() const;
    QLineEdit* editor() const;


signals:

    void textEdited(const QString& text);


protected:

    void mousePressEvent(QMouseEvent* event) override;


private slots:

    void finishEditing();


private:

    void startEditing();


private:

    QLabel* m_label = nullptr;
    QLineEdit* m_editor = nullptr;

    bool m_editable = true;
};


#endif
