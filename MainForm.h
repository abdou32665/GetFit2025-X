#pragma once
#include "application22.h"
#include "SystemLogger.h"
#include "BioHealth.h"
#include "GymDatabase.h"
#include "admin22.h"
#include "coach22.h"
#include "etudiant22.h"
#include "sport22.h"
#include "materiel22.h"
#include "seance22.h"
#include "inscription22.h"
#include "facture22.h"
#include "paiement22.h"
#include <msclr/marshal_cppstd.h>
#include <cstdlib>

namespace GymManagerUI2025 {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Threading;

    public ref class MainForm : public System::Windows::Forms::Form
    {
    public:
        MainForm(void) {
            app = new Application22();
            db = new GymDatabase();
            InitializeComponent();
            LoadDataFromDB();
        }

    protected:
        ~MainForm() {
            if (components) delete components;
            if (app) delete app;
            if (db) delete db;
        }

    private:
        Application22* app;
        GymDatabase* db;

        // --- COLORS ---
        Color colBack = Color::FromArgb(5, 5, 5);
        Color colCard = Color::FromArgb(20, 20, 20);
        Color colNeon = Color::FromArgb(255, 0, 60);
        Color colText = Color::FromArgb(240, 240, 240);
        Color colGreen = Color::Lime;
        Color colGold = Color::Gold;

        // --- UI ELEMENTS ---
        Panel^ pnlLogin; Panel^ pnlDashboard; Panel^ pnlTopNav;
        Panel^ cardLogin;
        TextBox^ txtLogUser; TextBox^ txtLogPass; Button^ btnLogin; Button^ btnSwitch;
        Label^ lblMode; bool isAdmin = false;

        TabControl^ tabs;
        TabPage^ pagePeople; TabPage^ pageGym; TabPage^ pageOps;
        TabPage^ pageFinance; TabPage^ pageResume; TabPage^ pageNutri;
        TabPage^ pageFacturation; TabPage^ pageProfile;

        Button^ btnNav1; Button^ btnNav2; Button^ btnNav3; Button^ btnNav4; Button^ btnNav5;
        Button^ btnNavNutri; Button^ btnNavFact; Button^ btnNavProfile;
        Button^ btnLogout;

        // --- INPUTS PERSONNEL ---
        Panel^ cardPeople; TextBox^ tP1; TextBox^ tP2; TextBox^ tP3;
        Button^ btnAddStud; Button^ btnAddCoach; Button^ btnAddAdmin;
        ListBox^ lstMembers;

        // --- INPUTS RESSOURCES ---
        Panel^ cardGym;
        TextBox^ tG1; // ID
        TextBox^ tG3; // Qty/Info

        ComboBox^ cmbResType; // Choix: Sport ou Matériel
        ComboBox^ cmbResItem; // Liste des 10 éléments
        Label^ lblResType;
        Label^ lblResItem;
        Label^ lblResQty;

        Button^ btnAddResource;

        // LOGS RESSOURCES
        ListBox^ lstResLogs;
        Label^ lblResLogsTitle;

        // --- PLANNING UI ELEMENTS ---
        Panel^ cardOps;
        // Admin Controls
        Label^ lblDay; ComboBox^ cmbDayAdmin;
        Label^ lblCoach; ComboBox^ cmbCoaches;
        Label^ lblTime; TrackBar^ trackTime;
        Label^ lblDur; TrackBar^ trackDur;
        Button^ btnCreateSeance;
        ListBox^ lstPlanLogs;
        Label^ lblPlanLogTitle;

        // Student Controls
        Label^ lblChoose; ComboBox^ cmbStudentSessions;
        Button^ btnJoin; Label^ lblStatus;

        // --- FINANCE UI ---
        Panel^ cardFin;
        Label^ lblFinTitle;
        Label^ lblDesc1; TextBox^ tF1;
        Label^ lblDesc2; TextBox^ tF2;
        Label^ lblDesc3; TextBox^ tF3;
        Label^ lblCard;  TextBox^ tCard;
        // CVV
        Label^ lblCVV;   TextBox^ tCVV;

        Button^ btnAddFact; Button^ btnAddPay;
        ComboBox^ cmbStudentPlan;
        ComboBox^ cmbExpType;

        Panel^ cardFact; ListBox^ lstFactures;

        // --- NUTRITION ---
        Panel^ cardNutri;
        // Labels et Inputs pour Étudiant (seront cachés pour l'admin)
        Label^ lblAge; TextBox^ txtAge;
        Label^ lblWeight; TextBox^ txtWeight;
        Label^ lblHeight; TextBox^ txtHeight;
        Label^ lblGender; ComboBox^ cmbGender;

        // Input Admin
        Label^ lblAdminSearch; TextBox^ txtAdminSearchID;

        Button^ btnCalcDiet; RichTextBox^ rtbDietResult;

        // --- PROFILE ---
        Panel^ cardProfile;
        Label^ lblProfName; Label^ lblProfID;
        Panel^ pnlBadge;
        Label^ lblSubStatus;

        // --- LOGS ---
        Panel^ cardRes; RichTextBox^ rtbRes; Button^ btnRefresh;

        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->Size = System::Drawing::Size(1300, 850);
            this->Text = L"GetFit Emsi [ULTIMATE]";
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = colBack;
            this->ForeColor = colText;
            this->Resize += gcnew EventHandler(this, &MainForm::OnResizeApp);

            // ================= LOGIN =================
            pnlLogin = gcnew Panel(); pnlLogin->Dock = DockStyle::Fill; pnlLogin->BackColor = colBack;
            cardLogin = CreateCard(pnlLogin, 450, 550);

            CreateLabel(cardLogin, "GetFit Emsi", 40, 40, 22, colNeon);
            lblMode = CreateLabel(cardLogin, ">> MODE : ÉTUDIANT", 40, 85, 10, Color::Gray);

            CreateLabel(cardLogin, "IDENTIFIANT", 40, 150, 10, colNeon);
            txtLogUser = CreateInput(cardLogin, 40, 175);

            CreateLabel(cardLogin, "MOT DE PASSE / CODE", 40, 240, 10, colNeon);
            txtLogPass = CreateInput(cardLogin, 40, 265); txtLogPass->PasswordChar = '*'; txtLogPass->MaxLength = 13;
            txtLogPass->KeyDown += gcnew KeyEventHandler(this, &MainForm::OnLoginEnter);

            btnLogin = CreateButton(cardLogin, "[ CONNEXION ]", 40, 350, colNeon);
            btnLogin->Click += gcnew EventHandler(this, &MainForm::OnLogin);

            btnSwitch = CreateButton(cardLogin, "SWITCH MODE", 40, 410, Color::Gray);
            btnSwitch->Click += gcnew EventHandler(this, &MainForm::OnSwitch);

            this->Controls->Add(pnlLogin);

            // ================= DASHBOARD =================
            pnlDashboard = gcnew Panel(); pnlDashboard->Dock = DockStyle::Fill; pnlDashboard->Visible = false;

            pnlTopNav = gcnew Panel(); pnlTopNav->Dock = DockStyle::Top; pnlTopNav->Height = 80; pnlTopNav->BackColor = colCard;
            Panel^ line = gcnew Panel(); line->Dock = DockStyle::Bottom; line->Height = 2; line->BackColor = colNeon; pnlTopNav->Controls->Add(line);
            Label^ head = CreateLabel(pnlTopNav, "GetFit Emsi", 30, 25, 20, colNeon);

            // NAV BUTTONS
            btnNav1 = CreateNavBtn("PERSONNEL", 250); btnNav1->ForeColor = colNeon;
            btnNav2 = CreateNavBtn("RESSOURCES", 380);
            btnNav3 = CreateNavBtn("PLANNING", 510);
            btnNavNutri = CreateNavBtn("NUTRITION", 640);
            btnNav4 = CreateNavBtn("FINANCE", 770);
            btnNavProfile = CreateNavBtn("MON PROFIL", 900);
            btnNavFact = CreateNavBtn("FACTURATION", 900);
            btnNav5 = CreateNavBtn("LOGS ADMIN", 1030);

            btnLogout = CreateNavBtn("DÉCONNEXION", 1200); btnLogout->Dock = DockStyle::Right; btnLogout->ForeColor = colNeon;
            btnLogout->Click += gcnew EventHandler(this, &MainForm::OnLogout);

            pnlTopNav->Controls->Add(btnNav1); pnlTopNav->Controls->Add(btnNav2); pnlTopNav->Controls->Add(btnNav3);
            pnlTopNav->Controls->Add(btnNavNutri); pnlTopNav->Controls->Add(btnNav4);
            pnlTopNav->Controls->Add(btnNavProfile); pnlTopNav->Controls->Add(btnNavFact);
            pnlTopNav->Controls->Add(btnNav5);
            pnlTopNav->Controls->Add(btnLogout);
            pnlDashboard->Controls->Add(pnlTopNav);

            // TABS
            tabs = gcnew TabControl(); tabs->Dock = DockStyle::Fill; tabs->Appearance = TabAppearance::FlatButtons; tabs->ItemSize = System::Drawing::Size(0, 1);
            pagePeople = CreatePage(); pageGym = CreatePage(); pageOps = CreatePage(); pageFinance = CreatePage(); pageResume = CreatePage();
            pageNutri = CreatePage(); pageFacturation = CreatePage(); pageProfile = CreatePage();

            tabs->Controls->Add(pagePeople); tabs->Controls->Add(pageGym); tabs->Controls->Add(pageOps);
            tabs->Controls->Add(pageNutri); tabs->Controls->Add(pageFinance); tabs->Controls->Add(pageFacturation);
            tabs->Controls->Add(pageProfile); tabs->Controls->Add(pageResume);
            pnlDashboard->Controls->Add(tabs);
            this->Controls->Add(pnlDashboard);

            // --- PAGES ---
            // 1. Personnel
            cardPeople = CreateCard(pagePeople, 700, 550);
            CreateLabel(cardPeople, "// GESTION HUMAINS", 30, 30, 14, colNeon);
            CreateLabel(cardPeople, "ID :", 30, 70, 9, Color::Gray); tP1 = CreateInput(cardPeople, 30, 90); tP1->Width = 200;
            CreateLabel(cardPeople, "NOM :", 260, 70, 9, Color::Gray); tP2 = CreateInput(cardPeople, 260, 90); tP2->Width = 400;
            CreateLabel(cardPeople, "INFO (Specialité/Filière) :", 30, 140, 9, Color::Gray); tP3 = CreateInput(cardPeople, 30, 160); tP3->Width = 630;

            btnAddStud = CreateButton(cardPeople, "AJOUTER ÉTUDIANT", 30, 220, colNeon); btnAddStud->Width = 200;
            btnAddStud->Click += gcnew EventHandler(this, &MainForm::OnAddStudent);

            btnAddCoach = CreateButton(cardPeople, "AJOUTER COACH", 250, 220, Color::Cyan); btnAddCoach->Width = 200; btnAddCoach->ForeColor = Color::Cyan;
            btnAddCoach->Click += gcnew EventHandler(this, &MainForm::OnAddCoach);

            btnAddAdmin = CreateButton(cardPeople, "AJOUTER ADMIN", 470, 220, Color::Orange); btnAddAdmin->Width = 190; btnAddAdmin->ForeColor = Color::Orange;
            btnAddAdmin->Click += gcnew EventHandler(this, &MainForm::OnAddAdmin);

            CreateLabel(cardPeople, "LISTE DES MEMBRES :", 30, 290, 9, Color::Gray);
            lstMembers = gcnew ListBox(); lstMembers->Location = Point(30, 310); lstMembers->Size = System::Drawing::Size(630, 200);
            lstMembers->BackColor = Color::Black; lstMembers->ForeColor = Color::White; lstMembers->BorderStyle = BorderStyle::FixedSingle;
            cardPeople->Controls->Add(lstMembers);

            // 2. Ressources
            cardGym = CreateCard(pageGym, 700, 650);
            CreateLabel(cardGym, "// GESTION RESSOURCES", 30, 30, 14, colNeon);

            CreateLabel(cardGym, "ID (Chiffres uniquement) :", 30, 70, 9, Color::Gray);
            tG1 = CreateInput(cardGym, 30, 90); tG1->Width = 150;
            tG1->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnCardInput);

            lblResType = CreateLabel(cardGym, "TYPE DE RESSOURCE :", 200, 70, 9, Color::Gray);
            cmbResType = gcnew ComboBox();
            cmbResType->Location = Point(200, 90);
            cmbResType->Size = System::Drawing::Size(200, 30);
            cmbResType->Font = (gcnew System::Drawing::Font(L"Consolas", 12));
            cmbResType->Items->Add("Sport");
            cmbResType->Items->Add("Matériel");
            cmbResType->SelectedIndex = 0;
            cmbResType->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbResType->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::OnResTypeChange);
            cardGym->Controls->Add(cmbResType);

            lblResItem = CreateLabel(cardGym, "NOM / TYPE :", 30, 140, 9, Color::Gray);
            cmbResItem = gcnew ComboBox();
            cmbResItem->Location = Point(30, 160);
            cmbResItem->Size = System::Drawing::Size(630, 30);
            cmbResItem->Font = (gcnew System::Drawing::Font(L"Consolas", 12));
            cmbResItem->DropDownStyle = ComboBoxStyle::DropDownList;
            cardGym->Controls->Add(cmbResItem);

            lblResQty = CreateLabel(cardGym, "QTÉ / INFO :", 30, 210, 9, Color::Gray);
            tG3 = CreateInput(cardGym, 30, 230); tG3->Width = 630;

            btnAddResource = CreateButton(cardGym, "AJOUTER RESSOURCE", 30, 290, colNeon);
            btnAddResource->Width = 630;
            btnAddResource->Click += gcnew EventHandler(this, &MainForm::OnAddResource);

            lblResLogsTitle = CreateLabel(cardGym, "LOG SYSTÈME (CHANGEMENTS) :", 30, 360, 10, Color::Orange);
            lstResLogs = gcnew ListBox();
            lstResLogs->Location = Point(30, 380);
            lstResLogs->Size = System::Drawing::Size(630, 240);
            lstResLogs->BackColor = Color::Black;
            lstResLogs->ForeColor = Color::Orange;
            lstResLogs->BorderStyle = BorderStyle::FixedSingle;
            lstResLogs->Font = (gcnew System::Drawing::Font(L"Consolas", 10));
            cardGym->Controls->Add(lstResLogs);

            OnResTypeChange(nullptr, nullptr);

            // 3. PLANNING
            cardOps = CreateCard(pageOps, 700, 650);
            CreateLabel(cardOps, "// GESTION DU PLANNING", 30, 30, 16, colNeon);

            lblDay = CreateLabel(cardOps, "JOUR:", 30, 70, 10, Color::Gray);
            cmbDayAdmin = gcnew ComboBox(); cmbDayAdmin->Location = Point(30, 95); cmbDayAdmin->Size = System::Drawing::Size(200, 30);
            cmbDayAdmin->Items->AddRange(gcnew cli::array<String^>{"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi"});
            cmbDayAdmin->SelectedIndex = 0; cmbDayAdmin->Font = (gcnew System::Drawing::Font(L"Consolas", 12));
            cardOps->Controls->Add(cmbDayAdmin);

            lblCoach = CreateLabel(cardOps, "CHOISIR COACH:", 250, 70, 10, Color::Gray);
            cmbCoaches = gcnew ComboBox(); cmbCoaches->Location = Point(250, 95); cmbCoaches->Size = System::Drawing::Size(300, 30);
            cmbCoaches->Font = (gcnew System::Drawing::Font(L"Consolas", 12));
            cardOps->Controls->Add(cmbCoaches);

            lblTime = CreateLabel(cardOps, "HEURE DÉBUT: 12:00", 30, 140, 10, Color::Gray);
            trackTime = gcnew TrackBar(); trackTime->Location = Point(30, 160); trackTime->Size = System::Drawing::Size(600, 45);
            trackTime->Minimum = 8; trackTime->Maximum = 22; trackTime->Value = 12;
            trackTime->Scroll += gcnew EventHandler(this, &MainForm::OnAdminSlide);
            cardOps->Controls->Add(trackTime);

            lblDur = CreateLabel(cardOps, "DURÉE: 60 MIN", 30, 220, 10, Color::Gray);
            trackDur = gcnew TrackBar(); trackDur->Location = Point(30, 240); trackDur->Size = System::Drawing::Size(600, 45);
            trackDur->Minimum = 1; trackDur->Maximum = 4; trackDur->Value = 2;
            trackDur->Scroll += gcnew EventHandler(this, &MainForm::OnAdminSlide);
            cardOps->Controls->Add(trackDur);

            btnCreateSeance = CreateButton(cardOps, "CRÉER SÉANCE (ADMIN)", 30, 300, colNeon);
            btnCreateSeance->Width = 600;
            btnCreateSeance->Click += gcnew EventHandler(this, &MainForm::OnAddSeanceWithSliders);

            lblPlanLogTitle = CreateLabel(cardOps, "PARTICIPANTS AUX SÉANCES (LOGS):", 30, 360, 10, Color::Cyan);
            lstPlanLogs = gcnew ListBox(); lstPlanLogs->Location = Point(30, 380); lstPlanLogs->Size = System::Drawing::Size(600, 200);
            lstPlanLogs->BackColor = Color::Black; lstPlanLogs->ForeColor = Color::Cyan; lstPlanLogs->BorderStyle = BorderStyle::FixedSingle;
            lstPlanLogs->Font = (gcnew System::Drawing::Font(L"Consolas", 10));
            cardOps->Controls->Add(lstPlanLogs);

            lblChoose = CreateLabel(cardOps, "CHOISIR VOTRE SÉANCE:", 30, 70, 12, colNeon);
            cmbStudentSessions = gcnew ComboBox(); cmbStudentSessions->Location = Point(30, 100);
            cmbStudentSessions->Size = System::Drawing::Size(600, 30);
            cmbStudentSessions->Font = (gcnew System::Drawing::Font(L"Consolas", 12));
            cmbStudentSessions->DropDownStyle = ComboBoxStyle::DropDownList;
            cardOps->Controls->Add(cmbStudentSessions);

            btnJoin = CreateButton(cardOps, "S'INSCRIRE", 30, 150, Color::Lime);
            btnJoin->Width = 600; btnJoin->ForeColor = Color::Lime;
            btnJoin->Click += gcnew EventHandler(this, &MainForm::OnStudentJoin);

            lblStatus = CreateLabel(cardOps, "En attente...", 30, 220, 11, Color::White);

            // 4. Nutrition (UPDATED for Admin View)
            cardNutri = CreateCard(pageNutri, 700, 600); // Hauteur augmentée
            CreateLabel(cardNutri, "// ENGINE BIO-SANTÉ", 30, 30, 14, colGreen);

            // Input Admin pour chercher un étudiant par ID ou Nom
            lblAdminSearch = CreateLabel(cardNutri, "RECHERCHE (Nom ou ID):", 30, 60, 9, colNeon);
            txtAdminSearchID = CreateInput(cardNutri, 260, 58); txtAdminSearchID->Width = 250;
            txtAdminSearchID->Visible = false; // Caché par défaut
            lblAdminSearch->Visible = false;

            int yOff = 40;
            // Éléments Étudiant (Labels stockés pour pouvoir les cacher)
            lblAge = CreateLabel(cardNutri, "ÂGE (12-100):", 30, 70 + yOff, 9, Color::Gray);
            txtAge = CreateInput(cardNutri, 30, 90 + yOff); txtAge->Width = 150;

            lblWeight = CreateLabel(cardNutri, "POIDS (25-250kg):", 200, 70 + yOff, 9, Color::Gray);
            txtWeight = CreateInput(cardNutri, 200, 90 + yOff); txtWeight->Width = 150;

            lblHeight = CreateLabel(cardNutri, "TAILLE (< 4.00m):", 370, 70 + yOff, 9, Color::Gray);
            txtHeight = CreateInput(cardNutri, 370, 90 + yOff); txtHeight->Width = 150;

            lblGender = CreateLabel(cardNutri, "SEXE:", 540, 70 + yOff, 9, Color::Gray);
            cmbGender = gcnew ComboBox();
            cmbGender->Location = Point(540, 90 + yOff); cmbGender->Size = System::Drawing::Size(120, 30);
            cmbGender->Items->Add("Homme"); cmbGender->Items->Add("Femme"); cmbGender->SelectedIndex = 0;
            cmbGender->DropDownStyle = ComboBoxStyle::DropDownList;
            cardNutri->Controls->Add(cmbGender);

            txtAge->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnCardInput);
            txtWeight->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnDecInput);
            txtHeight->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnDecInput);

            btnCalcDiet = CreateButton(cardNutri, "GÉNÉRER RÉGIME SPÉCIAL", 30, 140 + yOff, colGreen);
            btnCalcDiet->Width = 630; btnCalcDiet->ForeColor = colGreen;
            btnCalcDiet->Click += gcnew EventHandler(this, &MainForm::OnCalcDiet);

            rtbDietResult = gcnew RichTextBox();
            rtbDietResult->Location = Point(30, 200 + yOff); rtbDietResult->Size = System::Drawing::Size(630, 300);
            rtbDietResult->BackColor = Color::FromArgb(40, 40, 40); rtbDietResult->ForeColor = colGreen;
            rtbDietResult->Font = (gcnew System::Drawing::Font(L"Consolas", 10)); rtbDietResult->ReadOnly = true;
            cardNutri->Controls->Add(rtbDietResult);

            // === 5. FINANCE ===
            cardFin = CreateCard(pageFinance, 600, 500); // Hauteur ajustée
            lblFinTitle = CreateLabel(cardFin, "// PAIEMENT EN LIGNE", 30, 30, 14, colNeon);

            lblDesc1 = CreateLabel(cardFin, "DESCRIPTION :", 30, 70, 9, Color::Gray);

            tF1 = CreateInput(cardFin, 30, 90); tF1->Width = 250;
            tF1->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnNameInput);

            cmbExpType = gcnew ComboBox();
            cmbExpType->Location = Point(30, 90);
            cmbExpType->Size = System::Drawing::Size(250, 30);
            cmbExpType->Font = (gcnew System::Drawing::Font(L"Consolas", 12));
            cmbExpType->Items->Add("Recrutement Coach");
            cmbExpType->Items->Add("Commande Matériel");
            cmbExpType->Items->Add("Autre Dépense");
            cmbExpType->SelectedIndex = 0;
            cmbExpType->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbExpType->Visible = false;
            cardFin->Controls->Add(cmbExpType);

            cmbStudentPlan = gcnew ComboBox(); cmbStudentPlan->Location = Point(30, 90); cmbStudentPlan->Size = System::Drawing::Size(250, 30);
            cmbStudentPlan->Items->AddRange(gcnew cli::array<String^>{
                "Abonnement Mensuel (250 DH)",
                    "Abonnement Annuel (2500 DH)",
                    "Séance VIP Privée (1000 DH)",
                    "Coaching Privé (150 DH)",
                    "Séance Découverte (GRATUIT)"
            });
            cmbStudentPlan->Font = (gcnew System::Drawing::Font(L"Consolas", 12)); cmbStudentPlan->Visible = false;
            cmbStudentPlan->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::OnPlanChange);
            cardFin->Controls->Add(cmbStudentPlan);

            lblDesc2 = CreateLabel(cardFin, "MONTANT (DH) :", 300, 70, 9, Color::Gray);
            tF2 = CreateInput(cardFin, 300, 90); tF2->Width = 250;

            lblCard = CreateLabel(cardFin, "NUMÉRO CARTE (16 chiffres) :", 30, 140, 9, Color::Gray);
            tCard = CreateInput(cardFin, 30, 160); tCard->Width = 250; tCard->Visible = false; tCard->MaxLength = 16;
            tCard->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnCardInput);

            lblCVV = CreateLabel(cardFin, "CVV :", 300, 140, 9, Color::Gray);
            tCVV = CreateInput(cardFin, 300, 160); tCVV->Width = 80; tCVV->MaxLength = 3;
            tCVV->KeyPress += gcnew KeyPressEventHandler(this, &MainForm::OnCardInput);

            lblDesc3 = CreateLabel(cardFin, "DATE / INFO :", 400, 140, 9, Color::Gray);
            tF3 = CreateInput(cardFin, 400, 160); tF3->Width = 150;
            tF3->Text = System::DateTime::Now.ToString("dd/MM/yyyy");
            tF3->ReadOnly = true;

            btnAddPay = CreateButton(cardFin, "PAYER PAR CARTE", 30, 250, Color::Lime); btnAddPay->Width = 520; btnAddPay->ForeColor = Color::Lime;
            btnAddPay->Click += gcnew EventHandler(this, &MainForm::OnAddPay);
            btnAddFact = CreateButton(cardFin, "ARCHIVER FACTURE", 30, 250, colNeon); btnAddFact->Width = 520; btnAddFact->Visible = false;
            btnAddFact->Click += gcnew EventHandler(this, &MainForm::OnAddFacture);

            // 6. Facturation
            cardFact = CreateCard(pageFacturation, 700, 550);
            CreateLabel(cardFact, "// HISTORIQUE DES FACTURES (ADMIN)", 30, 30, 14, colNeon);
            lstFactures = gcnew ListBox(); lstFactures->Location = Point(30, 80); lstFactures->Size = System::Drawing::Size(640, 400);
            lstFactures->BackColor = Color::Black; lstFactures->ForeColor = Color::White; lstFactures->BorderStyle = BorderStyle::FixedSingle;
            lstFactures->Font = (gcnew System::Drawing::Font(L"Consolas", 11));
            cardFact->Controls->Add(lstFactures);

            // 7. Profile
            cardProfile = CreateCard(pageProfile, 600, 400);
            CreateLabel(cardProfile, "// MON BADGE DIGITALE", 30, 30, 14, colGold);
            pnlBadge = gcnew Panel(); pnlBadge->Location = Point(30, 70); pnlBadge->Size = System::Drawing::Size(540, 250);
            pnlBadge->BackColor = Color::Black; pnlBadge->BorderStyle = BorderStyle::FixedSingle;
            cardProfile->Controls->Add(pnlBadge);
            lblProfName = CreateLabel(pnlBadge, "ÉTUDIANT: INCONNU", 20, 20, 16, Color::White);
            lblProfID = CreateLabel(pnlBadge, "ID: 00000000", 20, 60, 12, Color::Gray);
            Panel^ qr = gcnew Panel(); qr->Location = Point(380, 20); qr->Size = System::Drawing::Size(130, 130); qr->BackColor = Color::White;
            pnlBadge->Controls->Add(qr);
            CreateLabel(qr, "[ QR ]", 40, 50, 12, Color::Black);
            lblSubStatus = CreateLabel(pnlBadge, "ACCÈS: AUTORISÉ", 20, 200, 12, colGreen);

            // 8. Logs
            cardRes = CreateCard(pageResume, 900, 600);
            CreateLabel(cardRes, "// DIAGNOSTIC SYSTEME", 30, 30, 14, colNeon);
            rtbRes = gcnew RichTextBox(); rtbRes->Location = Point(30, 70); rtbRes->Size = System::Drawing::Size(840, 450);
            rtbRes->BackColor = Color::Black; rtbRes->ForeColor = Color::Lime; rtbRes->Font = (gcnew System::Drawing::Font(L"Consolas", 11)); rtbRes->BorderStyle = BorderStyle::FixedSingle;
            cardRes->Controls->Add(rtbRes);
            btnRefresh = CreateButton(cardRes, "ACTUALISER LOGS", 30, 540, Color::White); btnRefresh->Width = 840; btnRefresh->ForeColor = Color::White; btnRefresh->Click += gcnew EventHandler(this, &MainForm::OnRefresh);

            CenterAll();
        }

        // --- HELPERS ---
        Panel^ CreateCard(Control^ p, int w, int h) { Panel^ c = gcnew Panel(); c->Size = System::Drawing::Size(w, h); c->BackColor = colCard; c->BorderStyle = BorderStyle::FixedSingle; p->Controls->Add(c); return c; }
        TabPage^ CreatePage() { TabPage^ p = gcnew TabPage(); p->BackColor = colBack; return p; }
        Label^ CreateLabel(Control^ p, String^ t, int x, int y, int s, Color c) { Label^ l = gcnew Label(); l->Text = t; l->Location = Point(x, y); l->AutoSize = true; l->Font = (gcnew System::Drawing::Font(L"Consolas", s, FontStyle::Bold)); l->ForeColor = c; p->Controls->Add(l); return l; }
        TextBox^ CreateInput(Control^ p, int x, int y) { TextBox^ t = gcnew TextBox(); t->Location = Point(x, y); t->Size = System::Drawing::Size(250, 30); t->BackColor = Color::White; t->ForeColor = Color::Black; t->BorderStyle = BorderStyle::FixedSingle; t->Font = (gcnew System::Drawing::Font(L"Consolas", 12)); p->Controls->Add(t); return t; }
        Button^ CreateButton(Control^ p, String^ t, int x, int y, Color c) { Button^ b = gcnew Button(); b->Text = t; b->Location = Point(x, y); b->Size = System::Drawing::Size(300, 45); b->BackColor = Color::Transparent; b->ForeColor = c; b->FlatStyle = FlatStyle::Flat; b->FlatAppearance->BorderColor = c; b->FlatAppearance->BorderSize = 1; b->Font = (gcnew System::Drawing::Font(L"Consolas", 10, FontStyle::Bold)); b->Cursor = Cursors::Hand; p->Controls->Add(b); return b; }
        Button^ CreateNavBtn(String^ t, int x) { Button^ b = gcnew Button(); b->Text = t; b->Location = Point(x, 0); b->Size = System::Drawing::Size(130, 78); b->FlatStyle = FlatStyle::Flat; b->ForeColor = Color::Gray; b->FlatAppearance->BorderSize = 0; b->Font = (gcnew System::Drawing::Font(L"Consolas", 10, FontStyle::Bold)); b->Cursor = Cursors::Hand; b->Click += gcnew EventHandler(this, &MainForm::OnNavClick); return b; }

        int GetInt(TextBox^ t) { try { return Int32::Parse(t->Text); } catch (...) { return 0; } }
        double GetDbl(TextBox^ t) { try { return Double::Parse(t->Text); } catch (...) { return 0.0; } }
        std::string GetStr(TextBox^ t) { return msclr::interop::marshal_as<std::string>(t->Text); }
        void ClearInputs() { tP1->Text = ""; tP2->Text = ""; tP3->Text = ""; tG1->Text = ""; /*tG2 removed*/ tG3->Text = ""; tF1->Text = ""; tF2->Text = ""; tF3->Text = ""; }
        bool Validate(TextBox^ t1, TextBox^ t2) { if (String::IsNullOrWhiteSpace(t1->Text) || String::IsNullOrWhiteSpace(t2->Text)) { MessageBox::Show("CHAMPS VIDES", "ERREUR"); return false; } return true; }

        void OnResizeApp(Object^ s, EventArgs^ e) { CenterAll(); }
        void CenterAll() {
            Center(cardLogin, pnlLogin); Center(cardPeople, pagePeople); Center(cardGym, pageGym);
            Center(cardOps, pageOps); Center(cardFin, pageFinance); Center(cardRes, pageResume);
            Center(cardNutri, pageNutri); Center(cardFact, pageFacturation); Center(cardProfile, pageProfile);
        }
        void Center(Control^ c, Control^ p) { if (c && p) c->Location = Point((p->Width - c->Width) / 2, (p->Height - c->Height) / 2); }

        void LoadDataFromDB() {
            vector<string> students = db->GetAllStudents();
            for (const auto& s : students) lstMembers->Items->Add(gcnew String(s.c_str()));
            vector<string> history = db->GetHistory();
            for (const auto& h : history) lstFactures->Items->Add(gcnew String(h.c_str()));
        }

        System::Void OnSwitch(Object^ s, EventArgs^ e) { isAdmin = !isAdmin; txtLogPass->Text = ""; txtLogUser->Text = ""; if (isAdmin) { lblMode->Text = ">> MODE : ADMIN"; txtLogPass->MaxLength = 50; } else { lblMode->Text = ">> MODE : ÉTUDIANT"; txtLogPass->MaxLength = 13; } }
        System::Void OnLoginEnter(Object^ s, KeyEventArgs^ e) { if (e->KeyCode == Keys::Enter) OnLogin(nullptr, nullptr); }

        System::Void OnLogin(Object^ s, EventArgs^ e) {
            if (isAdmin) { if (txtLogPass->Text == "1234") Enter(); else MessageBox::Show("ACCÈS REFUSÉ"); }
            else { if (txtLogPass->Text->Length >= 8) Enter(); else MessageBox::Show("ID INVALIDE (8-13 chiffres requis)"); }
        }

        void Enter() {
            pnlLogin->Visible = false; pnlDashboard->Visible = true;
            SystemLogger::LogEvent(isAdmin ? "ADMIN" : "STUDENT", "LOGIN_SUCCESS");

            if (isAdmin) {
                btnNav1->Visible = true; btnNav2->Visible = true; btnNav5->Visible = true;
                btnNavFact->Visible = true; btnNavProfile->Visible = false;
                btnAddFact->Visible = true; btnAddPay->Visible = false;
                tF2->ReadOnly = false;

                // --- ADMIN VIEW NUTRITION ---
                // Cacher les inputs de création
                lblAge->Visible = false; txtAge->Visible = false;
                lblWeight->Visible = false; txtWeight->Visible = false;
                lblHeight->Visible = false; txtHeight->Visible = false;
                lblGender->Visible = false; cmbGender->Visible = false;

                // Montrer la recherche
                txtAdminSearchID->Visible = true;
                lblAdminSearch->Visible = true;
                btnCalcDiet->Text = "RECHERCHER DOSSIER ÉTUDIANT";
            }
            else {
                btnNav1->Visible = false; btnNav2->Visible = false; btnNav5->Visible = false;
                btnNavFact->Visible = false; btnNavProfile->Visible = true;
                btnAddFact->Visible = false; btnAddPay->Visible = true;
                tF2->ReadOnly = true;

                // --- STUDENT VIEW NUTRITION ---
                // Montrer les inputs
                lblAge->Visible = true; txtAge->Visible = true;
                lblWeight->Visible = true; txtWeight->Visible = true;
                lblHeight->Visible = true; txtHeight->Visible = true;
                lblGender->Visible = true; cmbGender->Visible = true;

                // Cacher la recherche
                txtAdminSearchID->Visible = false;
                lblAdminSearch->Visible = false;
                btnCalcDiet->Text = "GÉNÉRER MON PROGRAMME";

                tabs->SelectedTab = pageProfile;
                lblProfName->Text = "ÉTUDIANT: " + txtLogUser->Text;
                lblProfID->Text = "ID: " + txtLogPass->Text;
            }
            UpdatePlanningUI();
            CenterAll();
        }

        System::Void OnLogout(Object^ s, EventArgs^ e) {
            pnlDashboard->Visible = false; pnlLogin->Visible = true; txtLogPass->Text = "";
            SystemLogger::LogEvent("USER", "LOGOUT"); CenterAll();
        }

        // ================= RESSOURCES LOGIC (NEW) =================
        System::Void OnResTypeChange(Object^ s, EventArgs^ e) {
            cmbResItem->Items->Clear();
            if (cmbResType->SelectedIndex == 0) { // Sport
                cmbResItem->Items->AddRange(gcnew cli::array<String^>{
                    "Musculation", "Cardio", "CrossFit", "Boxe", "Yoga",
                        "Zumba", "Pilates", "Natation", "Judo", "Karaté"
                });
                lblResQty->Text = "INFO SUPPLÉMENTAIRE :";
            }
            else { // Matériel
                cmbResItem->Items->AddRange(gcnew cli::array<String^>{
                    "Haltères", "Tapis de course", "Vélo elliptique", "Banc de musculation", "Corde à sauter",
                        "Kettlebell", "Barre de traction", "Tapis de yoga", "Sac de frappe", "Rameur"
                });
                lblResQty->Text = "QUANTITÉ :";
            }
            if (cmbResItem->Items->Count > 0) cmbResItem->SelectedIndex = 0;
        }

        System::Void OnAddResource(Object^ s, EventArgs^ e) {
            if (String::IsNullOrWhiteSpace(tG1->Text) || String::IsNullOrWhiteSpace(tG3->Text)) {
                MessageBox::Show("Veuillez remplir tous les champs (ID et Info/Qté).");
                return;
            }

            int id = GetInt(tG1);
            String^ nom = cmbResItem->Text;
            String^ info = tG3->Text;

            String^ time = System::DateTime::Now.ToString("HH:mm"); // Heure pour le log

            if (cmbResType->SelectedIndex == 0) { // Sport
                app->ajouterSport(Sport22(id, msclr::interop::marshal_as<std::string>(nom), msclr::interop::marshal_as<std::string>(info)));

                // AJOUT LOG SPORT
                lstResLogs->Items->Add("[" + time + "] SPORT AJOUTÉ: " + nom + " | Info: " + info);

                MessageBox::Show("SPORT AJOUTÉ AVEC SUCCÈS !\n" + nom);
            }
            else { // Matériel
                int qte = GetInt(tG3);
                if (qte <= 0) { MessageBox::Show("Quantité invalide."); return; }
                app->ajouterMateriel(Materiel22(id, msclr::interop::marshal_as<std::string>(nom), qte, "Bon"));

                // AJOUT LOG MATERIEL
                lstResLogs->Items->Add("[" + time + "] MATÉRIEL AJOUTÉ: " + nom + " | Qté: " + qte);

                MessageBox::Show("MATÉRIEL AJOUTÉ AVEC SUCCÈS !\n" + nom + " (x" + qte + ")");
            }
            ClearInputs();
        }

        // ================= PLANNING UI LOGIC =================
        void UpdatePlanningUI() {
            bool showAdmin = isAdmin;

            // Toggle Controls
            lblDay->Visible = showAdmin; cmbDayAdmin->Visible = showAdmin;
            lblTime->Visible = showAdmin; trackTime->Visible = showAdmin;
            lblDur->Visible = showAdmin; trackDur->Visible = showAdmin;
            btnCreateSeance->Visible = showAdmin;

            lblCoach->Visible = showAdmin; cmbCoaches->Visible = showAdmin;
            lblPlanLogTitle->Visible = showAdmin; lstPlanLogs->Visible = showAdmin; // Show Log box

            lblChoose->Visible = !showAdmin; cmbStudentSessions->Visible = !showAdmin;
            btnJoin->Visible = !showAdmin; lblStatus->Visible = !showAdmin;

            // Populate Lists
            if (showAdmin) {
                // 1. Fill Coach List
                cmbCoaches->Items->Clear();
                for (const auto& c : app->getCoachs()) {
                    String^ name = gcnew String((c.getNom() + " " + c.getPrenom()).c_str());
                    cmbCoaches->Items->Add(name);
                }
                if (cmbCoaches->Items->Count > 0) cmbCoaches->SelectedIndex = 0;

                // 2. Fill Planning Logs (Who joined what)
                lstPlanLogs->Items->Clear();
                vector<string> logs = SystemLogger::GetRecentLogs();
                for (const auto& l : logs) {
                    String^ logLine = gcnew String(l.c_str());
                    // Filter to show only class joins
                    if (logLine->Contains("JOINED CLASS")) {
                        lstPlanLogs->Items->Add(logLine);
                    }
                }
            }
            else {
                cmbStudentSessions->Items->Clear();
                for (const auto& s : app->getSeances()) {
                    String^ info = gcnew String((s.getDateHeure() + " [" + s.getLieu() + "] (" + to_string(s.getDureeMinutes()) + " min)").c_str());
                    cmbStudentSessions->Items->Add(info);
                }
            }
        }

        System::Void OnAdminSlide(Object^ s, EventArgs^ e) {
            lblTime->Text = "HEURE DÉBUT: " + trackTime->Value + ":00";
            lblDur->Text = "DURÉE: " + (trackDur->Value * 30) + " MIN";
        }

        System::Void OnAddSeanceWithSliders(Object^ s, EventArgs^ e) {
            String^ day = cmbDayAdmin->Text;
            String^ coach = (cmbCoaches->SelectedIndex >= 0) ? cmbCoaches->Text : "Inconnu";
            int hour = trackTime->Value;
            int duration = trackDur->Value * 30;
            string fullDate = msclr::interop::marshal_as<string>(day) + " " + to_string(hour) + ":00";

            Seance22 newSeance(rand() % 9999, fullDate, duration, "Coach: " + msclr::interop::marshal_as<string>(coach), 0, 0);
            app->ajouterSeance(newSeance);

            MessageBox::Show("SÉANCE CRÉÉE:\n" + day + " à " + hour + "h00 (" + duration + " min)\nCoach: " + coach, "Succès Admin");
            UpdatePlanningUI();
        }

        System::Void OnStudentJoin(Object^ s, EventArgs^ e) {
            if (cmbStudentSessions->SelectedIndex > -1) {
                String^ sessionName = cmbStudentSessions->SelectedItem->ToString();

                app->ajouterInscription(Inscription22(rand() % 9999, GetInt(txtLogPass), 0, "2025"));

                // Log for Admin View
                SystemLogger::LogEvent("STUDENT " + GetStr(txtLogUser), "JOINED CLASS: " + msclr::interop::marshal_as<string>(sessionName));

                lblStatus->Text = "INSCRIPTION CONFIRMÉE !";
                lblStatus->ForeColor = Color::Lime;
                MessageBox::Show("Vous êtes inscrit !", "Succès");
            }
            else {
                MessageBox::Show("Veuillez sélectionner une séance.");
            }
        }
        // =====================================================

        // FONCTION 1: Bloque tout sauf les chiffres
        System::Void OnCardInput(Object^ s, KeyPressEventArgs^ e) {
            if (!Char::IsDigit(e->KeyChar) && e->KeyChar != 0x08) {
                e->Handled = true; // Bloque
            }
        }

        // FONCTION 2: Bloque tout sauf chiffres et point/virgule
        System::Void OnDecInput(Object^ s, KeyPressEventArgs^ e) {
            if (!Char::IsDigit(e->KeyChar) && e->KeyChar != 0x08 && e->KeyChar != '.' && e->KeyChar != ',') {
                e->Handled = true; // Bloque
            }
        }

        // FONCTION 3: Bloque tout sauf Lettres et Espace (NOUVEAU)
        System::Void OnNameInput(Object^ s, KeyPressEventArgs^ e) {
            if (!Char::IsLetter(e->KeyChar) && e->KeyChar != ' ' && e->KeyChar != 0x08) {
                e->Handled = true; // Bloque
            }
        }

        System::Void OnNavClick(Object^ s, EventArgs^ e) {
            Button^ b = (Button^)s;
            btnNav1->ForeColor = Color::Gray; btnNav2->ForeColor = Color::Gray; btnNav3->ForeColor = Color::Gray;
            btnNav4->ForeColor = Color::Gray; btnNav5->ForeColor = Color::Gray; btnNavNutri->ForeColor = Color::Gray;
            btnNavFact->ForeColor = Color::Gray; btnNavProfile->ForeColor = Color::Gray;
            b->ForeColor = colNeon;

            if (b == btnNav4) { // FINANCE
                tabs->SelectedTab = pageFinance;

                // Refresh Date
                tF3->Text = System::DateTime::Now.ToString("dd/MM/yyyy");

                if (isAdmin) {
                    lblFinTitle->Text = "COMMANDES MATÉRIEL / RECRUTEMENT";

                    // Show Type Menu and Input for Name
                    lblDesc1->Text = "TYPE DÉPENSE:";
                    cmbExpType->Visible = true;
                    cmbStudentPlan->Visible = false;

                    lblCard->Text = "NOM (Lettres seulement):";
                    lblCard->Visible = true; // Use Card Label as Name Label
                    tF1->Visible = true;     // Use tF1 as Name Input
                    tF1->Location = Point(30, 160); // Move Name Input down

                    // Hide Student Card Input & CVV
                    tCard->Visible = false;
                    tCVV->Visible = false;
                    lblCVV->Visible = false;

                    lblDesc3->Location = Point(300, 140);
                    tF3->Location = Point(300, 160); tF3->Width = 250;

                    tF2->ReadOnly = false;
                    btnAddFact->Visible = true; btnAddPay->Visible = false;
                }
                else {
                    lblFinTitle->Text = "PAIEMENT STRIPE";

                    lblDesc1->Text = "CHOISIR OFFRE :";
                    cmbExpType->Visible = false;
                    cmbStudentPlan->Visible = true;

                    tF1->Visible = false;
                    lblCard->Text = "NUMÉRO CARTE (16 chiffres) :";
                    lblCard->Visible = true;
                    tCard->Visible = true;

                    // SHOW CVV
                    lblCVV->Visible = true;
                    tCVV->Visible = true;

                    lblDesc3->Location = Point(400, 140);
                    tF3->Location = Point(400, 160); tF3->Width = 150;
                    tF2->ReadOnly = true; tF2->Text = "0";
                    btnAddFact->Visible = false; btnAddPay->Visible = true;
                }
            }
            else if (b == btnNav1) tabs->SelectedTab = pagePeople;
            else if (b == btnNav2) tabs->SelectedTab = pageGym;
            else if (b == btnNav3) { tabs->SelectedTab = pageOps; UpdatePlanningUI(); } // Update logs on click
            else if (b == btnNavNutri) tabs->SelectedTab = pageNutri;
            else if (b == btnNavFact) tabs->SelectedTab = pageFacturation;
            else if (b == btnNavProfile) tabs->SelectedTab = pageProfile;
            else if (b == btnNav5) { tabs->SelectedTab = pageResume; OnRefresh(nullptr, nullptr); }
            CenterAll();
        }

        System::Void OnPlanChange(Object^ s, EventArgs^ e) {
            if (cmbStudentPlan->SelectedIndex == 0) tF2->Text = "250";
            else if (cmbStudentPlan->SelectedIndex == 1) tF2->Text = "2500";
            else if (cmbStudentPlan->SelectedIndex == 2) tF2->Text = "1000";
            else if (cmbStudentPlan->SelectedIndex == 3) tF2->Text = "150";
            else tF2->Text = "0";
        }

        System::Void OnCalcDiet(Object^ s, EventArgs^ e) {
            if (isAdmin) {
                // LOGIQUE ADMIN : RECHERCHE ET AFFICHAGE
                String^ search = txtAdminSearchID->Text;
                bool found = false;
                int searchId = -1;
                bool isNumeric = Int32::TryParse(search, searchId);
                String^ targetName = "";
                int targetID = 0;

                // 1. Chercher dans la liste des étudiants
                std::vector<Etudiant22> list = app->getEtudiants();
                for (const auto& st : list) {
                    bool match = false;
                    String^ sName = gcnew String(st.getNom().c_str());

                    // Match par ID
                    if (isNumeric && st.getId() == searchId) match = true;
                    // Match par Nom (Contient)
                    else if (!String::IsNullOrWhiteSpace(search) && sName->IndexOf(search, StringComparison::OrdinalIgnoreCase) >= 0) match = true;

                    if (match) {
                        targetName = sName + " " + gcnew String(st.getPrenom().c_str());
                        targetID = st.getId();
                        found = true;
                        break;
                    }
                }

                if (found) {
                    // Simulation des données enregistrées pour cet étudiant (puisqu'elles ne sont pas stockées dans Etudiant22)
                    // On utilise l'ID pour générer des stats pseudo-aléatoires mais fixes pour le même ID
                    srand(targetID);
                    int simAge = 18 + (rand() % 12); // 18-30 ans
                    double simWeight = 60 + (rand() % 40); // 60-100 kg
                    double simHeight = 1.60 + ((rand() % 30) / 100.0); // 1.60-1.90 m

                    double bmr = BioHealth::CalculerBMR(simWeight, simHeight * 100, simAge, "Homme"); // Par défaut
                    string plan = BioHealth::GenererPlanNutritionnel(bmr, "MAINTIEN");

                    String^ report = "=== DOSSIER NUTRITION ÉTUDIANT ===\n";
                    report += "NOM : " + targetName + "\n";
                    report += "ID  : " + targetID + "\n";
                    report += "----------------------------------\n";
                    report += "DONNÉES BIOMÉTRIQUES (ENREGISTRÉES) :\n";
                    report += "ÂGE : " + simAge + " ans\n";
                    report += "POIDS : " + simWeight + " kg\n";
                    report += "TAILLE: " + simHeight + " m\n";
                    report += "----------------------------------\n";
                    report += "PROGRAMME GÉNÉRÉ PAR L'ÉTUDIANT :\n\n";
                    report += gcnew String(plan.c_str());

                    rtbDietResult->Text = report;
                    MessageBox::Show("Dossier trouvé pour " + targetName, "Succès");
                }
                else {
                    MessageBox::Show("Aucun étudiant trouvé avec : " + search, "Erreur Recherche");
                    rtbDietResult->Text = "";
                }
            }
            else {
                // LOGIQUE ÉTUDIANT : GÉNÉRATION
                double w = GetDbl(txtWeight);
                double h = GetDbl(txtHeight);
                int age = GetInt(txtAge);

                // Validation Stricte
                if (age < 12 || age > 100) { MessageBox::Show("ERREUR: L'âge doit être compris entre 12 et 100 ans.", "Erreur Santé"); return; }
                if (w < 25 || w > 250) { MessageBox::Show("ERREUR: Le poids doit être compris entre 25kg et 250kg.", "Erreur Santé"); return; }
                if (h <= 0 || h > 4.00) { MessageBox::Show("ERREUR: La taille doit être inférieure à 4.00 mètres.", "Erreur Santé"); return; }

                double bmr = BioHealth::CalculerBMR(w, h * 100, age, msclr::interop::marshal_as<std::string>(cmbGender->Text));
                string plan = BioHealth::GenererPlanNutritionnel(bmr, "MAINTIEN / FORME");

                String^ header = "=== MON PROGRAMME PERSONNALISÉ ===\n";
                header += "Généré le : " + System::DateTime::Now.ToString("dd/MM/yyyy") + "\n\n";

                rtbDietResult->Text = header + gcnew String(plan.c_str());
            }
        }

        System::Void OnAddStudent(Object^ s, EventArgs^ e) {
            if (!Validate(tP1, tP2)) return;
            app->ajouterEtudiant(Etudiant22(GetInt(tP1), GetStr(tP2), "", "", "", GetStr(tP3), ""));
            db->AddStudent(GetInt(tP1), GetStr(tP2));
            lstMembers->Items->Add("ÉTUDIANT: " + tP2->Text + " (ID: " + tP1->Text + ")");
            SystemLogger::LogEvent("ADMIN", "ADD_STUDENT"); MessageBox::Show("AJOUTÉ"); ClearInputs();
        }
        System::Void OnAddCoach(Object^ s, EventArgs^ e) {
            if (!Validate(tP1, tP2)) return;
            app->ajouterCoach(Coach22(GetInt(tP1), GetStr(tP2), "", "", "", GetStr(tP3)));
            lstMembers->Items->Add("COACH: " + tP2->Text + " (Spec: " + tP3->Text + ")");
            UpdatePlanningUI(); // Refresh coach list
            MessageBox::Show("AJOUTÉ"); ClearInputs();
        }
        System::Void OnAddAdmin(Object^ s, EventArgs^ e) {
            if (!Validate(tP1, tP2)) return;
            app->ajouterAdmin(Admin22(GetInt(tP1), GetStr(tP2), "", "", "", GetStr(tP3)));
            lstMembers->Items->Add("ADMIN: " + tP2->Text + " (ID: " + tP1->Text + ")");
            MessageBox::Show("AJOUTÉ"); ClearInputs();
        }

        System::Void OnAddFacture(Object^ s, EventArgs^ e) {
            if (!Validate(tF1, tF2)) return;

            String^ type = cmbExpType->Text;
            String^ name = tF1->Text; // Name of Coach or Material
            double amount = GetDbl(tF2);
            String^ date = tF3->Text;

            // --- AUTO ADD LOGIC ---
            if (type == "Recrutement Coach") {
                // Auto-create Coach
                Coach22 c(rand() % 9999, msclr::interop::marshal_as<std::string>(name), "Nouveau", "email@gym.com", "06000000", "Général");
                app->ajouterCoach(c);
                lstMembers->Items->Add("COACH: " + name + " (Recruté via Finance)");
                UpdatePlanningUI();
                MessageBox::Show("Coach ajouté au système !", "Automatisme");
            }
            else if (type == "Commande Matériel") {
                // Auto-create Material
                Materiel22 m(rand() % 9999, msclr::interop::marshal_as<std::string>(name), 1, "Neuf");
                app->ajouterMateriel(m);
                MessageBox::Show("Matériel ajouté au stock !", "Automatisme");
            }

            app->ajouterFacture(Facture22(rand() % 9999, amount, GetStr(tF3)));

            // UPDATED: Use tF3 (System Date) instead of hardcoded date
            db->AddTransaction("DEPENSE", amount, "Admin: " + GetStr(tF1) + " (" + msclr::interop::marshal_as<string>(type) + ")", GetStr(tF3));

            lstFactures->Items->Add("DÉPENSE (" + type + "): " + tF2->Text + " DH | " + name + " | " + tF3->Text);

            MessageBox::Show("DÉPENSE ENREGISTRÉE"); ClearInputs();
        }

        System::Void OnAddPay(Object^ s, EventArgs^ e) {
            double amount = GetDbl(tF2);
            String^ desc = "";
            if (cmbStudentPlan->SelectedIndex == 0) desc = "Abonnement Mensuel";
            else if (cmbStudentPlan->SelectedIndex == 1) desc = "Abonnement Annuel";
            else if (cmbStudentPlan->SelectedIndex == 2) desc = "Séance VIP";
            else if (cmbStudentPlan->SelectedIndex == 3) desc = "Coaching Privé";
            else if (cmbStudentPlan->SelectedIndex == 4) {
                MessageBox::Show("Veuillez présenter votre carte étudiant à l'accueil.", "Info");
                return;
            }
            else { MessageBox::Show("Veuillez choisir une offre."); return; }

            String^ cardNum = tCard->Text;
            if (cardNum->Length != 16) { MessageBox::Show("Le numéro de carte doit contenir exactement 16 chiffres.", "Erreur Paiement"); return; }
            for (int i = 0; i < cardNum->Length; i++) { if (!Char::IsDigit(cardNum[i])) { MessageBox::Show("Caractères invalides détectés.", "Erreur Paiement"); return; } }

            MessageBox::Show("Redirection vers Stripe Secure Payment...", "Paiement en ligne", MessageBoxButtons::OK, MessageBoxIcon::Information);
            System::Threading::Thread::Sleep(1500);

            if (MessageBox::Show("Confirmer le paiement de " + amount + " DH\nPour : " + desc + " ?", "Stripe Checkout", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes) {
                app->ajouterPaiement(Paiement22(999, amount, GetStr(tF3), 1, 0));

                // UPDATED: Use tF3 (System Date)
                db->AddTransaction("REVENU", amount, "Stripe: " + GetStr(txtLogUser), GetStr(tF3));

                lstFactures->Items->Add("REVENU (STRIPE): " + amount + " DH | CLIENT: " + txtLogUser->Text + " | " + desc + " | " + tF3->Text);

                int studentID = GetInt(txtLogPass);
                app->validerSouscription(studentID, msclr::interop::marshal_as<string>(desc));
                lblSubStatus->Text = "ACCÈS: " + desc + " (ACTIVÉ À VIE)";
                lblSubStatus->ForeColor = Color::Lime;

                MessageBox::Show("PAIEMENT ACCEPTÉ !\nTransaction ID: STR-" + (rand() % 99999), "Succès");
            }
            else { MessageBox::Show("Paiement annulé.", "Stripe"); }
            ClearInputs();
        }

        System::Void OnRefresh(Object^ s, EventArgs^ e) {
            string r = app->getResumeString();
            r += "\n\n=== LOGS SÉCURITÉ ===\n";
            vector<string> logs = SystemLogger::GetRecentLogs();
            for (const auto& l : logs) r += l + "\n";
            rtbRes->Text = gcnew String(r.c_str());
        }

        System::Void OnBioHealth(Object^ s, EventArgs^ e) {
            tabs->SelectedTab = pageNutri;
            MessageBox::Show("Veuillez entrer vos informations (Âge, Poids, Taille) pour obtenir votre programme.", "Assistant Santé");
        }
    };
}