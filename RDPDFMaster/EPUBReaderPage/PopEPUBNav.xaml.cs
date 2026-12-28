using RDDLib.epub;
using System.Collections.Generic;
using Windows.UI;
using Windows.UI.Xaml;
using Windows.UI.Xaml.Controls;
using Windows.UI.Xaml.Media;

namespace RDEPUBReader
{
    /// <summary>
    /// Table of contents of an EPUB book, one level at a time (same behaviour as the PDF PopOutline).
    /// </summary>
    public sealed partial class PopEPUBNav : UserControl
    {
        public delegate void OnNavSelected(int pageno);
        private OnNavSelected m_callback;
        private readonly Stack<EPUBNav> m_parents = new Stack<EPUBNav>();

        public PopEPUBNav()
        {
            this.InitializeComponent();
        }
        /// <summary>
        /// List the first level of the table of contents.
        /// </summary>
        /// <param name="doc">Opened EPUB document</param>
        /// <param name="callback">Called with the page NO. of the item the user picked</param>
        /// <returns>False if the book has no table of contents.</returns>
        public bool loadNav(EPUBDoc doc, OnNavSelected callback)
        {
            m_callback = callback;
            mPanel.Background = new SolidColorBrush(Color.FromArgb(255, 255, 255, 160));
            EPUBNav root = doc.GetRootNav();
            if (root == null) return false;
            list(root);
            return true;
        }
        private void list(EPUBNav first)
        {
            mContent.Children.Clear();
            if (m_parents.Count > 0)
                mContent.Children.Add(createParent());
            for (EPUBNav item = first; item != null; item = item.next)
                mContent.Children.Add(createItem(first, item));
        }
        private Button createParent()
        {
            Button btn = new Button();
            btn.Content = new TextBlock() { Text = "<Parent", Width = 200 };
            btn.Width = 200;
            btn.Height = 30;
            btn.Click += (object sender, RoutedEventArgs e) => list(m_parents.Pop());
            return btn;
        }
        private StackPanel createItem(EPUBNav first, EPUBNav item)
        {
            StackPanel panel = new StackPanel();
            panel.Orientation = Orientation.Horizontal;
            panel.Height = 30;

            EPUBNav child = item.child;
            double width = (child == null) ? 200 : 160;
            Button btn = new Button();
            btn.Content = new TextBlock() { Text = item.label ?? "", Width = width };
            btn.Width = width;
            btn.Height = 30;
            int pageno = item.page;
            btn.Click += (object sender, RoutedEventArgs e) =>
            {
                if (pageno >= 0) m_callback?.Invoke(pageno);
            };
            panel.Children.Add(btn);

            if (child != null)
            {
                Button expand = new Button();
                expand.Content = ">";
                expand.Width = 40;
                expand.Height = 30;
                expand.Click += (object sender, RoutedEventArgs e) =>
                {
                    m_parents.Push(first);
                    list(child);
                };
                panel.Children.Add(expand);
            }
            return panel;
        }
    }
}
