#ifndef DHT11SERVICE_H
#define DHT11SERVICE_H

#include <QObject>
#include <QThread>
#include <QTimer>

class Dht11Worker;

/** DHT11 在独立线程读取，避免主线程 busy-wait 导致 UI 掉帧 */
class Dht11Service : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double temperature READ temperature NOTIFY readingChanged)
    Q_PROPERTY(double humidity READ humidity NOTIFY readingChanged)
    Q_PROPERTY(bool available READ available NOTIFY readingChanged)
    Q_PROPERTY(bool simulated READ simulated NOTIFY readingChanged)
    Q_PROPERTY(QString statusText READ statusText NOTIFY readingChanged)
    Q_PROPERTY(QString chipPath READ chipPath WRITE setChipPath NOTIFY configChanged)
    Q_PROPERTY(int lineOffset READ lineOffset WRITE setLineOffset NOTIFY configChanged)
    Q_PROPERTY(QVariantList tempHistory READ tempHistory NOTIFY historyChanged)
    Q_PROPERTY(QVariantList humidityHistory READ humidityHistory NOTIFY historyChanged)

public:
    explicit Dht11Service(QObject *parent = nullptr);
    ~Dht11Service() override;

    double temperature() const { return m_temp; }
    double humidity() const { return m_humidity; }
    bool available() const { return m_available; }
    bool simulated() const { return m_simulated; }
    QString statusText() const;
    QString chipPath() const { return m_chipPath; }
    int lineOffset() const { return m_lineOffset; }
    QVariantList tempHistory() const;
    QVariantList humidityHistory() const;

    void setChipPath(const QString &path);
    void setLineOffset(int offset);
    Q_INVOKABLE void setGpioPin(int pin) { setLineOffset(pin); }

signals:
    void readingChanged();
    void historyChanged();
    void configChanged();

private slots:
    void requestPoll();
    void onReading(bool ok, double temp, double humidity, const QString &error);

private:
    void applyWorkerConfig();

    QString m_chipPath = QStringLiteral("/dev/gpiochip0");
    int m_lineOffset = 4;
    QTimer *m_timer = nullptr;
    QTimer *m_historyTimer = nullptr;
    QThread *m_workerThread = nullptr;
    Dht11Worker *m_worker = nullptr;
    double m_temp = 24.0;
    double m_humidity = 55.0;
    bool m_available = false;
    bool m_simulated = true;
    QString m_lastError;
    QList<double> m_tempHistory;
    QList<double> m_humidityHistory;
    static constexpr int kHistoryMax = 288;
    static constexpr int kHistoryIntervalMs = 300000;
};

#endif
