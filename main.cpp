/* Парсинг xml файла "xml.test"
 *
 *      Программа потегово считывает xml файл. Если попадается тег TContextCMD или TCont программа соответственно выводит команду (атрибут Data)
 *   либо имя (атрибут Name), команду (атрибут Data). Так же программа считывает атрибут Type,
 *   который нужен для работы с коммандой определенного типа.
 *
 *      Для определения Request или Response, используется счетчик "count", в случае если тег == "TContextCMD", count++, после
 *   происходит проверка на четность, после чего выводится "Request" или "Response"
 *
 *   04.10.2025
 *   Соколов Л.А
 */


#include <iostream>
#include <QFile>
#include <QXmlStreamReader>
#include <QString>



int main(void)
{

    QFile file("C:/Users/Lev/Documents/qt_projects/interview_project/test.xml");         //укажите свой путь к файлу xml

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return -1;

    QXmlStreamReader reader(&file);

    unsigned char count = 0;


    while (!reader.atEnd() && !reader.hasError())
    {

        reader.readNext();

        if (reader.isStartElement())
        {

            QString name = reader.name().toString();
            QXmlStreamAttributes attributes = reader.attributes();


            if (name == "TContextCMD")
            {

                std::cout << std::endl << std::endl << std::endl;        //делаем отступ перед следующим тегом  "TContextCMD"

                count++;


                if (count % 2)                                    // (count % 2) ~ (count % 2 != 0) т.к. true это все что != 0,
                    std::cout << "Request" << std::endl;          // определяем Response или Request
                else
                    std::cout << "Response" << std::endl;


                QString Command = attributes.value("Data").toString();
                std::cout << "Command: " << Command.toStdString() << std::endl;

            }

            else if (name == "TCont")

            {

                QString Name = attributes.value("Name").toString();

                if (Name == "MsgHdr" || Name == "Cmd" || Name == "PIN" || Name == "PAN" || Name == "ErrCode" || Name == "PIN_ENCR")
                {

                    QString Type = attributes.value("Type").toString();

                    QString StorageLen = attributes.value("StorageLen").toString();

                    QString Data = attributes.value("Data").toString();
                    std::cout << Name.toStdString() << ": " << Data.toStdString() << std::endl;

                }


            }

        }

    }


    if (reader.hasError())
        std::cerr << "XML Error: " << reader.errorString().toStdString() << std::endl;


    file.close();

    return 0;
}
