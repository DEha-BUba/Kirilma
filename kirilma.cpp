#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <vector>

const double C_ISIK = 299792458.0;
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const int SIMULATION_WIDTH = 800;
const int SIMULATION_HEIGHT = 600;

double dereceToRadyan(double derece) {
    return derece * 3.14159265358979323846 / 180.0;
}

double radyanToDerece(double radyan) {
    return radyan * 180.0 / 3.14159265358979323846;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), 
                           "Isin Kirilma Simulasyonu - Snell Yasasi");
    
    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Font yuklenemedi! Program kapaniyor." << std::endl;
        return -1;
    }
    
    // Parametreler
    double n1 = 1.5;  // Yoğun ortam (cam)
    double n2 = 1.0;  // Seyrek ortam (hava)
    double gelisAcisi = 50.0;  // Kritik açıdan büyük (cam-hava için kritik ~42°)
    double kirilmaAcisi = 0.0;
    bool tamYansima = false;
    
    // UI elementleri
    sf::Text textN1, textN2, textAci, textKritik, textSonuc, textOrtam1, textOrtam2;
    textN1.setFont(font);
    textN2.setFont(font);
    textAci.setFont(font);
    textKritik.setFont(font);
    textSonuc.setFont(font);
    textOrtam1.setFont(font);
    textOrtam2.setFont(font);
    
    textN1.setCharacterSize(18);
    textN2.setCharacterSize(18);
    textAci.setCharacterSize(18);
    textKritik.setCharacterSize(16);
    textSonuc.setCharacterSize(16);
    textOrtam1.setCharacterSize(20);
    textOrtam2.setCharacterSize(20);
    
    textN1.setFillColor(sf::Color::White);
    textN2.setFillColor(sf::Color::White);
    textAci.setFillColor(sf::Color::White);
    textKritik.setFillColor(sf::Color(255, 200, 100));
    textSonuc.setFillColor(sf::Color::Yellow);
    textOrtam1.setFillColor(sf::Color(100, 150, 200));
    textOrtam2.setFillColor(sf::Color(100, 200, 150));
    
    textN1.setPosition(20, 20);
    textN2.setPosition(20, 50);
    textAci.setPosition(20, 90);
    textKritik.setPosition(20, 130);
    textSonuc.setPosition(20, 170);
    
    // Input için
    bool aciGiris = false;
    std::string aciStr = "";
    bool n1Giris = false;
    std::string n1Str = "";
    bool n2Giris = false;
    std::string n2Str = "";
    
    sf::Text textInput;
    textInput.setFont(font);
    textInput.setCharacterSize(14);
    textInput.setFillColor(sf::Color(150, 150, 150));
    textInput.setPosition(20, WINDOW_HEIGHT - 40);
    textInput.setString("n1, n2 veya aci degerine tiklayin -> sayi girin -> ENTER");

    // Bilgi paneli buton ve panel elemanlari
    bool bilgiPanelAcik = false;
    sf::RectangleShape bilgiButon(sf::Vector2f(24.f, 24.f));
    bilgiButon.setPosition(WINDOW_WIDTH - 39.f, WINDOW_HEIGHT - 39.f);
    bilgiButon.setFillColor(sf::Color(45, 55, 85));
    bilgiButon.setOutlineColor(sf::Color(130, 150, 210));
    bilgiButon.setOutlineThickness(2.f);

    sf::Text textBilgiButon;
    textBilgiButon.setFont(font);
    textBilgiButon.setCharacterSize(14);
    textBilgiButon.setFillColor(sf::Color::White);
    textBilgiButon.setString("i");
    textBilgiButon.setPosition(WINDOW_WIDTH - 31.f, WINDOW_HEIGHT - 38.f);

    sf::RectangleShape bilgiPanel(sf::Vector2f(330.f, 145.f));
    bilgiPanel.setPosition(55.f, WINDOW_HEIGHT - 185.f);
    bilgiPanel.setFillColor(sf::Color(20, 25, 35, 235));
    bilgiPanel.setOutlineColor(sf::Color(150, 170, 220));
    bilgiPanel.setOutlineThickness(2.f);

    sf::Text textPanelBaslik;
    textPanelBaslik.setFont(font);
    textPanelBaslik.setCharacterSize(18);
    textPanelBaslik.setFillColor(sf::Color(220, 230, 255));
    textPanelBaslik.setString("Bilgi Paneli");
    textPanelBaslik.setPosition(70.f, WINDOW_HEIGHT - 175.f);

    sf::Text textYapimci;
    textYapimci.setFont(font);
    textYapimci.setCharacterSize(17);
    textYapimci.setFillColor(sf::Color::White);
    textYapimci.setString("Yapimci : Deha Kaan Togan");
    textYapimci.setPosition(70.f, WINDOW_HEIGHT - 140.f);

    sf::Text textSinif;
    textSinif.setFont(font);
    textSinif.setCharacterSize(17);
    textSinif.setFillColor(sf::Color::White);
    textSinif.setString("Sinif : 7/D");
    textSinif.setPosition(70.f, WINDOW_HEIGHT - 112.f);

    sf::RectangleShape kapatmaButon(sf::Vector2f(84.f, 32.f));
    kapatmaButon.setPosition(286.f, WINDOW_HEIGHT - 78.f);
    kapatmaButon.setFillColor(sf::Color(120, 55, 55));
    kapatmaButon.setOutlineColor(sf::Color(220, 170, 170));
    kapatmaButon.setOutlineThickness(2.f);

    sf::Text textKapat;
    textKapat.setFont(font);
    textKapat.setCharacterSize(16);
    textKapat.setFillColor(sf::Color::White);
    textKapat.setString("Kapat");
    textKapat.setPosition(307.f, WINDOW_HEIGHT - 73.f);
    
    // Grafik elementleri
    int offsetX = (WINDOW_WIDTH - SIMULATION_WIDTH) / 2;
    int offsetY = (WINDOW_HEIGHT - SIMULATION_HEIGHT) / 2;
    
    // ORTA NOKTA - Işının buluşma noktası (arayüzün ortası)
    int ortaNoktaX = offsetX + SIMULATION_WIDTH/2;
    int ortaNoktaY = offsetY + SIMULATION_HEIGHT/2;
    
    // Arayüz çizgisi (ortadaki yatay ayırıcı)
    sf::RectangleShape arayuz(sf::Vector2f(SIMULATION_WIDTH, 3));
    arayuz.setFillColor(sf::Color::White);
    arayuz.setPosition(offsetX, offsetY + SIMULATION_HEIGHT/2);
    
    // Normal çizgisi (dikey - arayüzün ortasında)
    sf::RectangleShape normal(sf::Vector2f(3, SIMULATION_HEIGHT));
    normal.setFillColor(sf::Color(100, 100, 100));
    normal.setPosition(ortaNoktaX, offsetY);
    
    // Ortam etiketleri
    textOrtam1.setString("--- Ortam 1 (n1) ---");
    textOrtam1.setPosition(offsetX + 20, offsetY + 20);
    textOrtam2.setString("--- Ortam 2 (n2) ---");
    textOrtam2.setPosition(offsetX + 20, offsetY + SIMULATION_HEIGHT/2 + 20);
    
    // Işınlar için noktalar
    std::vector<sf::CircleShape> gelenIsin;
    std::vector<sf::CircleShape> kirilanIsin;  // Kırılan veya yansıyan ışın
    
    window.setFramerateLimit(60);
    
    while (window.isOpen()) {
        // Hesaplamaları yap
        double kritikAci = -1;
        if (n1 > n2) {
            double sinKritik = n2 / n1;
            if (sinKritik <= 1.0) {
                kritikAci = radyanToDerece(asin(sinKritik));
            }
        }
        
        double gelisRad = dereceToRadyan(gelisAcisi);
        double sinKirilma = (n1 / n2) * sin(gelisRad);
        
        // Tam yansıma kontrolü
        if (sinKirilma > 1.0) {
            tamYansima = true;
            kirilmaAcisi = 0;
        } else {
            tamYansima = false;
            kirilmaAcisi = radyanToDerece(asin(sinKirilma));
        }
        
        // Işın çizimini güncelle
        gelenIsin.clear();
        kirilanIsin.clear();
        
        // GELEN IŞIN: SOL ÜST köşeden ORTA NOKTAYA doğru
        double gelisUzunluk = 350;
        
        // Açıya göre başlangıç noktasını hesapla (orta noktadan geriye doğru)
        int baslangicX = ortaNoktaX - static_cast<int>(gelisUzunluk * sin(gelisRad));
        int baslangicY = ortaNoktaY - static_cast<int>(gelisUzunluk * cos(gelisRad));
        
        // Gelen ışını çiz (sarı)
        double step = 3.0;
        double t = 0;
        double toplamUzunluk = sqrt(pow(ortaNoktaX - baslangicX, 2) + pow(ortaNoktaY - baslangicY, 2));
        
        while (t <= toplamUzunluk) {
            int x = baslangicX + static_cast<int>(t * sin(gelisRad));
            int y = baslangicY + static_cast<int>(t * cos(gelisRad));
            
            if (x >= offsetX && x <= offsetX + SIMULATION_WIDTH &&
                y >= offsetY && y <= offsetY + SIMULATION_HEIGHT) {
                sf::CircleShape nokta(2);
                nokta.setFillColor(sf::Color::Yellow);
                nokta.setPosition(x, y);
                gelenIsin.push_back(nokta);
            }
            t += step;
        }
        
        // KIRILAN veya YANSITILAN IŞIN
        if (!tamYansima) {
            // Normal kırılma: ORTA NOKTADAN SAĞ ALTA doğru (mavi)
            double kirilmaRad = dereceToRadyan(kirilmaAcisi);
            double kirilmaUzunluk = 400;
            
            t = step;
            while (t <= kirilmaUzunluk) {
                int x = ortaNoktaX + static_cast<int>(t * sin(kirilmaRad));
                int y = ortaNoktaY + static_cast<int>(t * cos(kirilmaRad));
                
                if (x > offsetX + SIMULATION_WIDTH) break;
                if (x >= offsetX && x <= offsetX + SIMULATION_WIDTH &&
                    y >= offsetY && y <= offsetY + SIMULATION_HEIGHT) {
                    sf::CircleShape nokta(2);
                    nokta.setFillColor(sf::Color::Cyan);
                    nokta.setPosition(x, y);
                    kirilanIsin.push_back(nokta);
                }
                t += step;
            }
        } else {
            // TAM YANSIMA: Işın ORTA NOKTADAN SAĞ ÜSTE doğru yansır (simetrik)
            // Yansıma açısı = Geliş açısı
            double yansimaRad = dereceToRadyan(gelisAcisi);
            double yansimaUzunluk = 400;
            
            t = step;
            while (t <= yansimaUzunluk) {
                // Yansıyan ışın: Gelen ışının simetriği (sağ üste doğru)
                // Normalin diğer tarafında, aynı açıyla
                int x = ortaNoktaX + static_cast<int>(t * sin(yansimaRad));  // Sağa doğru
                int y = ortaNoktaY - static_cast<int>(t * cos(yansimaRad));  // Yukarı doğru (çünkü aynı ortamda kalır)
                
                if (x > offsetX + SIMULATION_WIDTH) break;
                if (x >= offsetX && x <= offsetX + SIMULATION_WIDTH &&
                    y >= offsetY && y <= offsetY + SIMULATION_HEIGHT) {
                    sf::CircleShape nokta(2);
                    nokta.setFillColor(sf::Color(255, 165, 0));  // Turuncu
                    nokta.setPosition(x, y);
                    kirilanIsin.push_back(nokta);
                }
                t += step;
            }
        }
        
        // ORTA NOKTAYA kırmızı bir nokta koy (buluşma noktası)
        sf::CircleShape bulusmaNoktasi(5);
        bulusmaNoktasi.setFillColor(sf::Color::Red);
        bulusmaNoktasi.setPosition(ortaNoktaX - 5, ortaNoktaY - 5);
        
        // Açı gösterge çizgileri
        std::vector<sf::Vertex> aciCizgileri;
        
        // Gelen açı göstergesi (sarı)
        for(int i = 0; i <= 30; i++) {
            double angle = gelisRad * i / 30.0;
            int x2 = ortaNoktaX - static_cast<int>(80 * sin(angle));
            int y2 = ortaNoktaY - static_cast<int>(80 * cos(angle));
            
            sf::Vertex line[] = {
                sf::Vertex(sf::Vector2f(ortaNoktaX, ortaNoktaY), sf::Color(255, 255, 100, 80)),
                sf::Vertex(sf::Vector2f(x2, y2), sf::Color(255, 255, 100, 80))
            };
            window.draw(line, 2, sf::Lines);
        }
        
        // Kırılma/Yansıma açısı göstergesi
        if (!tamYansima) {
            // Kırılma açısı (mavi)
            double kirilmaRad = dereceToRadyan(kirilmaAcisi);
            for(int i = 0; i <= 30; i++) {
                double angle = kirilmaRad * i / 30.0;
                int x2 = ortaNoktaX + static_cast<int>(80 * sin(angle));
                int y2 = ortaNoktaY + static_cast<int>(80 * cos(angle));
                
                sf::Vertex line[] = {
                    sf::Vertex(sf::Vector2f(ortaNoktaX, ortaNoktaY), sf::Color(100, 200, 255, 80)),
                    sf::Vertex(sf::Vector2f(x2, y2), sf::Color(100, 200, 255, 80))
                };
                window.draw(line, 2, sf::Lines);
            }
        } else {
            // Yansıma açısı (turuncu)
            double yansimaRad = dereceToRadyan(gelisAcisi);
            for(int i = 0; i <= 30; i++) {
                double angle = yansimaRad * i / 30.0;
                int x2 = ortaNoktaX + static_cast<int>(80 * sin(angle));
                int y2 = ortaNoktaY - static_cast<int>(80 * cos(angle));
                
                sf::Vertex line[] = {
                    sf::Vertex(sf::Vector2f(ortaNoktaX, ortaNoktaY), sf::Color(255, 165, 0, 80)),
                    sf::Vertex(sf::Vector2f(x2, y2), sf::Color(255, 165, 0, 80))
                };
                window.draw(line, 2, sf::Lines);
            }
        }
        
        // Textleri güncelle
        std::stringstream ss;
        ss << "n1 (Kirilma Indeksi): " << std::fixed << std::setprecision(4) << n1 << " (tikla degistir)";
        textN1.setString(ss.str());
        ss.str("");
        ss << "n2 (Kirilma Indeksi): " << std::fixed << std::setprecision(4) << n2 << " (tikla degistir)";
        textN2.setString(ss.str());
        ss.str("");
        ss << "Gelis Acisi: " << std::fixed << std::setprecision(2) << gelisAcisi << "° (tikla degistir)";
        textAci.setString(ss.str());
        ss.str("");
        if (n1 > n2 && kritikAci > 0) {
            ss << "Kritik Aci: " << std::fixed << std::setprecision(2) << kritikAci << "°";
            if (gelisAcisi > kritikAci) {
                ss << "  *** TAM YANSIMA SINIRI GECILDI! ***";
            }
        } else {
            ss << "Kritik Aci: Yok (n1 <= n2)";
        }
        textKritik.setString(ss.str());
        ss.str("");
        
        if (tamYansima) {
            ss << "SONUC: TAM YANSIMA! (θ1=" << std::fixed << std::setprecision(2) << gelisAcisi 
               << "° > θk=" << std::fixed << std::setprecision(2) << kritikAci << "°)";
            ss << "  Yansima Acisi = " << std::fixed << std::setprecision(2) << gelisAcisi << "°";
        } else {
            ss << "SONUC: Kirilma Acisi = " << std::fixed << std::setprecision(2) << kirilmaAcisi << "°";
            if (n1 < n2 && kirilmaAcisi < gelisAcisi) {
                ss << " (Normale YAKLASTI - Yogun ortama giris)";
            } else if (n1 > n2 && kirilmaAcisi > gelisAcisi) {
                ss << " (Normalden UZAKLASTI - Seyrek ortama gecis)";
            }
        }
        textSonuc.setString(ss.str());
        
        // Ortam etiketlerini güncelle
        ss.str("");
        ss << "--- Ortam 1 (n1 = " << std::fixed << std::setprecision(3) << n1 << ") ---";
        textOrtam1.setString(ss.str());
        ss.str("");
        ss << "--- Ortam 2 (n2 = " << std::fixed << std::setprecision(3) << n2 << ") ---";
        textOrtam2.setString(ss.str());
        
        // Input text
        if (n1Giris) {
            textInput.setString("n1 girin: " + n1Str + "_");
            textInput.setFillColor(sf::Color::Green);
        } else if (n2Giris) {
            textInput.setString("n2 girin: " + n2Str + "_");
            textInput.setFillColor(sf::Color::Green);
        } else if (aciGiris) {
            textInput.setString("Aci girin: " + aciStr + "_");
            textInput.setFillColor(sf::Color::Green);
        } else {
            textInput.setString("n1, n2 veya aci degerine tiklayin -> sayi girin -> ENTER | ESC: Cikis");
            textInput.setFillColor(sf::Color(150, 150, 150));
        }
        
        // Event handling
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.scancode == sf::Keyboard::Scan::Escape) {
                    window.close();
                }
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mouse(event.mouseButton.x, event.mouseButton.y);

                // Sol alttaki mini buton ile panel ac/kapat
                sf::FloatRect bilgiButonAlan = bilgiButon.getGlobalBounds();
                sf::FloatRect panelKapatAlan = kapatmaButon.getGlobalBounds();
                if (bilgiButonAlan.contains(static_cast<float>(mouse.x), static_cast<float>(mouse.y))) {
                    bilgiPanelAcik = !bilgiPanelAcik;
                    continue;
                }
                if (bilgiPanelAcik && panelKapatAlan.contains(static_cast<float>(mouse.x), static_cast<float>(mouse.y))) {
                    bilgiPanelAcik = false;
                    continue;
                }
                
                if (mouse.x > 20 && mouse.x < 350) {
                    if (mouse.y > 20 && mouse.y < 45) {
                        n1Giris = true;
                        n2Giris = false;
                        aciGiris = false;
                        n1Str.clear();
                    } else if (mouse.y > 50 && mouse.y < 75) {
                        n1Giris = false;
                        n2Giris = true;
                        aciGiris = false;
                        n2Str.clear();
                    } else if (mouse.y > 90 && mouse.y < 115) {
                        n1Giris = false;
                        n2Giris = false;
                        aciGiris = true;
                        aciStr.clear();
                    } else {
                        n1Giris = n2Giris = aciGiris = false;
                    }
                } else {
                    n1Giris = n2Giris = aciGiris = false;
                }
            }
            
            if (event.type == sf::Event::TextEntered) {
                if (n1Giris) {
                    if (event.text.unicode == 13 && !n1Str.empty()) {
                        try {
                            double val = std::stod(n1Str);
                            if (val > 0 && val <= 5) n1 = val;
                        } catch(...) {}
                        n1Giris = false;
                    } else if (event.text.unicode == 8 && !n1Str.empty()) {
                        n1Str.pop_back();
                    } else if ((event.text.unicode >= 48 && event.text.unicode <= 57) || event.text.unicode == 46) {
                        if (event.text.unicode == 46 && n1Str.find('.') != std::string::npos) {}
                        else n1Str += static_cast<char>(event.text.unicode);
                    }
                } else if (n2Giris) {
                    if (event.text.unicode == 13 && !n2Str.empty()) {
                        try {
                            double val = std::stod(n2Str);
                            if (val > 0 && val <= 5) n2 = val;
                        } catch(...) {}
                        n2Giris = false;
                    } else if (event.text.unicode == 8 && !n2Str.empty()) {
                        n2Str.pop_back();
                    } else if ((event.text.unicode >= 48 && event.text.unicode <= 57) || event.text.unicode == 46) {
                        if (event.text.unicode == 46 && n2Str.find('.') != std::string::npos) {}
                        else n2Str += static_cast<char>(event.text.unicode);
                    }
                } else if (aciGiris) {
                    if (event.text.unicode == 13 && !aciStr.empty()) {
                        try {
                            double val = std::stod(aciStr);
                            if (val >= 0 && val <= 90) gelisAcisi = val;
                        } catch(...) {}
                        aciGiris = false;
                    } else if (event.text.unicode == 8 && !aciStr.empty()) {
                        aciStr.pop_back();
                    } else if ((event.text.unicode >= 48 && event.text.unicode <= 57) || event.text.unicode == 46) {
                        if (event.text.unicode == 46 && aciStr.find('.') != std::string::npos) {}
                        else aciStr += static_cast<char>(event.text.unicode);
                    }
                }
            }
        }
        
        // Çizim
        window.clear(sf::Color(30, 30, 40));
        
        // Ortamları çiz
        sf::RectangleShape ortam1(sf::Vector2f(SIMULATION_WIDTH, SIMULATION_HEIGHT/2));
        ortam1.setFillColor(sf::Color(20, 30, 45, 100));
        ortam1.setPosition(offsetX, offsetY);
        window.draw(ortam1);
        
        sf::RectangleShape ortam2(sf::Vector2f(SIMULATION_WIDTH, SIMULATION_HEIGHT/2));
        ortam2.setFillColor(sf::Color(20, 45, 30, 100));
        ortam2.setPosition(offsetX, offsetY + SIMULATION_HEIGHT/2);
        window.draw(ortam2);
        
        // Izgara çizgileri
        for(int i = 0; i <= SIMULATION_WIDTH; i += 50) {
            sf::Vertex line[] = {
                sf::Vertex(sf::Vector2f(offsetX + i, offsetY), sf::Color(50, 50, 60)),
                sf::Vertex(sf::Vector2f(offsetX + i, offsetY + SIMULATION_HEIGHT), sf::Color(50, 50, 60))
            };
            window.draw(line, 2, sf::Lines);
        }
        
        for(int i = 0; i <= SIMULATION_HEIGHT; i += 50) {
            sf::Vertex line[] = {
                sf::Vertex(sf::Vector2f(offsetX, offsetY + i), sf::Color(50, 50, 60)),
                sf::Vertex(sf::Vector2f(offsetX + SIMULATION_WIDTH, offsetY + i), sf::Color(50, 50, 60))
            };
            window.draw(line, 2, sf::Lines);
        }
        
        // Arayüz ve normal
        window.draw(arayuz);
        window.draw(normal);
        
        // Ortam etiketleri
        window.draw(textOrtam1);
        window.draw(textOrtam2);
        
        // Işın noktaları
        for(auto& nokta : gelenIsin) window.draw(nokta);
        for(auto& nokta : kirilanIsin) window.draw(nokta);
        
        // Buluşma noktası (kırmızı nokta)
        window.draw(bulusmaNoktasi);
        
        // Textler
        window.draw(textN1);
        window.draw(textN2);
        window.draw(textAci);
        window.draw(textKritik);
        window.draw(textSonuc);
        window.draw(textInput);

        // Bilgi paneli tusu ve panel
        window.draw(bilgiButon);
        window.draw(textBilgiButon);
        if (bilgiPanelAcik) {
            window.draw(bilgiPanel);
            window.draw(textPanelBaslik);
            window.draw(textYapimci);
            window.draw(textSinif);
            window.draw(kapatmaButon);
            window.draw(textKapat);
        }
        
        window.display();
    }
    
    return 0;
}